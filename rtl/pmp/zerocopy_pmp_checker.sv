// =============================================================================
// zerocopy_pmp_checker.sv
// Protocol-Aware PMP Checker with CXL SourceID Support
// =============================================================================
//
// This module implements the core PMP checking logic with Zero-Copy extensions:
//   1. Standard RISC-V PMP address matching (TOR, NA4, NAPOT)
//   2. CXL SourceID verification (checks WHO is accessing, not just WHERE)
//   3. Temporal grants (time-limited access for zero-copy DMA)
//
// Key Innovation: Enables GPU to directly access TEE memory regions when
// M-mode firmware grants temporary permission, eliminating bounce buffers.
//
// =============================================================================

module zerocopy_pmp_checker
  import zerocopy_pmp_pkg::*;
(
  input  logic                              clk,
  input  logic                              rst_n,

  // PMP entry configuration (from CSR module)
  input  zerocopy_pmp_entry_t [NUM_PMP_ENTRIES-1:0] pmp_entries,

  // Check request interface
  input  pmp_check_req_t                    check_req,
  output pmp_check_resp_t                   check_resp,

  // Violation output (for logging/interrupt)
  output violation_record_t                 violation,

  // Timestamp input (for temporal grants)
  input  logic [63:0]                       cycle_count
);

  // ---------------------------------------------------------------------------
  // Internal Signals
  // ---------------------------------------------------------------------------

  // Per-entry match results
  logic [NUM_PMP_ENTRIES-1:0] addr_match;
  logic [NUM_PMP_ENTRIES-1:0] sourceid_match;
  logic [NUM_PMP_ENTRIES-1:0] perm_match;
  logic [NUM_PMP_ENTRIES-1:0] temporal_valid;
  logic [NUM_PMP_ENTRIES-1:0] full_match;

  // Priority encoder output
  logic [3:0]                 first_match_idx;
  logic                       any_match;

  // Previous entry address (for TOR mode)
  logic [ADDR_WIDTH-1:0]      prev_addr [NUM_PMP_ENTRIES];

  // ---------------------------------------------------------------------------
  // Address Matching Logic (per RISC-V PMP spec)
  // ---------------------------------------------------------------------------

  // Compute previous addresses for TOR mode
  always_comb begin
    prev_addr[0] = '0;
    for (int i = 1; i < NUM_PMP_ENTRIES; i++) begin
      prev_addr[i] = pmp_entries[i-1].addr;
    end
  end

  // Check address match for each entry
  generate
    for (genvar i = 0; i < NUM_PMP_ENTRIES; i++) begin : gen_addr_match

      logic addr_in_range;
      logic [ADDR_WIDTH-1:0] napot_mask;
      logic [ADDR_WIDTH-1:0] napot_base;

      // NAPOT mask calculation: find lowest set bit, mask below it
      assign napot_mask = pmp_entries[i].addr ^ (pmp_entries[i].addr + 1'b1);
      assign napot_base = pmp_entries[i].addr & ~napot_mask;

      always_comb begin
        addr_in_range = 1'b0;

        case (pmp_entries[i].addr_mode)
          PMP_OFF: begin
            addr_in_range = 1'b0;
          end

          PMP_TOR: begin
            // Top of Range: match if prev_addr <= addr < entry_addr
            addr_in_range = (check_req.addr >= prev_addr[i]) &&
                           (check_req.addr < pmp_entries[i].addr);
          end

          PMP_NA4: begin
            // Naturally aligned 4-byte region
            addr_in_range = (check_req.addr[ADDR_WIDTH-1:2] ==
                            pmp_entries[i].addr[ADDR_WIDTH-1:2]);
          end

          PMP_NAPOT: begin
            // Naturally aligned power-of-two
            addr_in_range = ((check_req.addr & ~napot_mask) == napot_base);
          end
        endcase

        addr_match[i] = addr_in_range && check_req.valid;
      end

    end
  endgenerate

  // ---------------------------------------------------------------------------
  // SourceID Matching Logic (Zero-Copy extension)
  // ---------------------------------------------------------------------------

  generate
    for (genvar i = 0; i < NUM_PMP_ENTRIES; i++) begin : gen_sourceid_match

      always_comb begin
        if (!pmp_entries[i].sourceid_en) begin
          // SourceID checking disabled - match any source
          sourceid_match[i] = 1'b1;
        end else begin
          // Check if request SourceID matches allowed mask
          // Simple implementation: exact match or in allowed set
          sourceid_match[i] = (check_req.sourceid & pmp_entries[i].sourceid_mask) != '0;
        end
      end

    end
  endgenerate

  // ---------------------------------------------------------------------------
  // Permission Matching Logic
  // ---------------------------------------------------------------------------

  generate
    for (genvar i = 0; i < NUM_PMP_ENTRIES; i++) begin : gen_perm_match

      always_comb begin
        case (check_req.access_type)
          ACCESS_READ:  perm_match[i] = pmp_entries[i].perm.r;
          ACCESS_WRITE: perm_match[i] = pmp_entries[i].perm.w;
          ACCESS_EXEC:  perm_match[i] = pmp_entries[i].perm.x;
          default:      perm_match[i] = 1'b0;
        endcase
      end

    end
  endgenerate

  // ---------------------------------------------------------------------------
  // Temporal Grant Validation
  // ---------------------------------------------------------------------------

  generate
    for (genvar i = 0; i < NUM_PMP_ENTRIES; i++) begin : gen_temporal_check

      always_comb begin
        if (!pmp_entries[i].temporal_grant) begin
          // No temporal grant - always valid
          temporal_valid[i] = 1'b1;
        end else begin
          // Check if grant has expired
          temporal_valid[i] = (pmp_entries[i].grant_timeout > 0);
        end
      end

    end
  endgenerate

  // ---------------------------------------------------------------------------
  // Combined Match Logic
  // ---------------------------------------------------------------------------

  always_comb begin
    for (int i = 0; i < NUM_PMP_ENTRIES; i++) begin
      full_match[i] = addr_match[i] &
                      sourceid_match[i] &
                      perm_match[i] &
                      temporal_valid[i];
    end
  end

  // ---------------------------------------------------------------------------
  // Priority Encoder (first matching entry wins)
  // ---------------------------------------------------------------------------

  always_comb begin
    first_match_idx = '0;
    any_match = 1'b0;

    for (int i = 0; i < NUM_PMP_ENTRIES; i++) begin
      if (full_match[i] && !any_match) begin
        first_match_idx = i[3:0];
        any_match = 1'b1;
      end
    end
  end

  // ---------------------------------------------------------------------------
  // Response Generation
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      check_resp <= '0;
    end else begin
      check_resp.valid         <= check_req.valid;
      check_resp.allowed       <= any_match;
      check_resp.matching_entry<= first_match_idx;
      check_resp.is_temporal   <= any_match ?
                                  pmp_entries[first_match_idx].temporal_grant : 1'b0;
    end
  end

  // ---------------------------------------------------------------------------
  // Violation Recording
  // ---------------------------------------------------------------------------

  always_ff @(posedge clk or negedge rst_n) begin
    if (!rst_n) begin
      violation <= '0;
    end else if (check_req.valid && !any_match) begin
      // Record the violation
      violation.valid       <= 1'b1;
      violation.addr        <= check_req.addr;
      violation.sourceid    <= check_req.sourceid;
      violation.access_type <= check_req.access_type;
      violation.timestamp   <= cycle_count;
    end else begin
      violation.valid <= 1'b0;
    end
  end

endmodule : zerocopy_pmp_checker
