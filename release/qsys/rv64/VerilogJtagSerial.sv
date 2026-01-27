// JTAG Serial interface module for RocketChip debug
// Provides JTAG-to-serial bridge for debug access

module VerilogJtagSerial (
    input  logic clock,
    input  logic reset,

    // JTAG interface
    input  logic jtag_TCK,
    input  logic jtag_TMS,
    input  logic jtag_TDI,
    output logic jtag_TDO,
    input  logic jtag_TRST,

    // Serial interface to debug module
    output logic serial_tl_valid,
    input  logic serial_tl_ready,
    output logic [31:0] serial_tl_bits,

    input  logic serial_tl_out_valid,
    output logic serial_tl_out_ready,
    input  logic [31:0] serial_tl_out_bits
);

    // JTAG TAP controller states
    typedef enum logic [3:0] {
        TEST_LOGIC_RESET = 4'h0,
        RUN_TEST_IDLE    = 4'h1,
        SELECT_DR_SCAN   = 4'h2,
        CAPTURE_DR       = 4'h3,
        SHIFT_DR         = 4'h4,
        EXIT1_DR         = 4'h5,
        PAUSE_DR         = 4'h6,
        EXIT2_DR         = 4'h7,
        UPDATE_DR        = 4'h8,
        SELECT_IR_SCAN   = 4'h9,
        CAPTURE_IR       = 4'hA,
        SHIFT_IR         = 4'hB,
        EXIT1_IR         = 4'hC,
        PAUSE_IR         = 4'hD,
        EXIT2_IR         = 4'hE,
        UPDATE_IR        = 4'hF
    } tap_state_t;

    tap_state_t tap_state, tap_next;

    // JTAG registers
    logic [4:0]  ir_reg;  // Instruction register
    logic [31:0] dr_reg;  // Data register
    logic [31:0] id_reg;  // ID register
    logic [31:0] dtm_reg; // Debug transport module register

    // Constants
    localparam IDCODE = 32'h10000FFF;  // RocketChip JTAG ID

    // Instruction opcodes
    localparam IR_IDCODE = 5'h01;
    localparam IR_DTM_ACCESS = 5'h10;
    localparam IR_BYPASS = 5'h1F;

    // Synchronize JTAG signals to clock domain
    logic jtag_tck_sync, jtag_tms_sync, jtag_tdi_sync, jtag_trst_sync;
    logic jtag_tck_prev;

    always_ff @(posedge clock) begin
        if (reset) begin
            jtag_tck_sync <= 1'b0;
            jtag_tck_prev <= 1'b0;
            jtag_tms_sync <= 1'b1;
            jtag_tdi_sync <= 1'b0;
            jtag_trst_sync <= 1'b1;
        end else begin
            jtag_tck_sync <= jtag_TCK;
            jtag_tck_prev <= jtag_tck_sync;
            jtag_tms_sync <= jtag_TMS;
            jtag_tdi_sync <= jtag_TDI;
            jtag_trst_sync <= jtag_TRST;
        end
    end

    // Detect JTAG clock edge
    wire jtag_tck_rising = jtag_tck_sync && !jtag_tck_prev;
    wire jtag_tck_falling = !jtag_tck_sync && jtag_tck_prev;

    // TAP state machine
    always_ff @(posedge clock) begin
        if (reset || !jtag_trst_sync) begin
            tap_state <= TEST_LOGIC_RESET;
        end else if (jtag_tck_rising) begin
            tap_state <= tap_next;
        end
    end

    // TAP next state logic
    always_comb begin
        case (tap_state)
            TEST_LOGIC_RESET: tap_next = jtag_tms_sync ? TEST_LOGIC_RESET : RUN_TEST_IDLE;
            RUN_TEST_IDLE:    tap_next = jtag_tms_sync ? SELECT_DR_SCAN : RUN_TEST_IDLE;
            SELECT_DR_SCAN:   tap_next = jtag_tms_sync ? SELECT_IR_SCAN : CAPTURE_DR;
            CAPTURE_DR:       tap_next = jtag_tms_sync ? EXIT1_DR : SHIFT_DR;
            SHIFT_DR:         tap_next = jtag_tms_sync ? EXIT1_DR : SHIFT_DR;
            EXIT1_DR:         tap_next = jtag_tms_sync ? UPDATE_DR : PAUSE_DR;
            PAUSE_DR:         tap_next = jtag_tms_sync ? EXIT2_DR : PAUSE_DR;
            EXIT2_DR:         tap_next = jtag_tms_sync ? UPDATE_DR : SHIFT_DR;
            UPDATE_DR:        tap_next = jtag_tms_sync ? SELECT_DR_SCAN : RUN_TEST_IDLE;
            SELECT_IR_SCAN:   tap_next = jtag_tms_sync ? TEST_LOGIC_RESET : CAPTURE_IR;
            CAPTURE_IR:       tap_next = jtag_tms_sync ? EXIT1_IR : SHIFT_IR;
            SHIFT_IR:         tap_next = jtag_tms_sync ? EXIT1_IR : SHIFT_IR;
            EXIT1_IR:         tap_next = jtag_tms_sync ? UPDATE_IR : PAUSE_IR;
            PAUSE_IR:         tap_next = jtag_tms_sync ? EXIT2_IR : PAUSE_IR;
            EXIT2_IR:         tap_next = jtag_tms_sync ? UPDATE_IR : SHIFT_IR;
            UPDATE_IR:        tap_next = jtag_tms_sync ? SELECT_DR_SCAN : RUN_TEST_IDLE;
            default:          tap_next = TEST_LOGIC_RESET;
        endcase
    end

    // Instruction register operations
    always_ff @(posedge clock) begin
        if (reset) begin
            ir_reg <= IR_IDCODE;
        end else if (jtag_tck_rising) begin
            case (tap_state)
                CAPTURE_IR: ir_reg <= IR_IDCODE;
                SHIFT_IR:   ir_reg <= {jtag_tdi_sync, ir_reg[4:1]};
                UPDATE_IR:  ; // IR is updated in UPDATE_IR state
            endcase
        end
    end

    // Data register operations
    always_ff @(posedge clock) begin
        if (reset) begin
            dr_reg <= 32'h0;
            id_reg <= IDCODE;
            dtm_reg <= 32'h0;
        end else if (jtag_tck_rising) begin
            case (tap_state)
                CAPTURE_DR: begin
                    case (ir_reg)
                        IR_IDCODE:     dr_reg <= id_reg;
                        IR_DTM_ACCESS: dr_reg <= dtm_reg;
                        default:       dr_reg <= 32'h0;
                    endcase
                end
                SHIFT_DR: begin
                    dr_reg <= {jtag_tdi_sync, dr_reg[31:1]};
                end
                UPDATE_DR: begin
                    if (ir_reg == IR_DTM_ACCESS) begin
                        dtm_reg <= dr_reg;
                    end
                end
            endcase
        end
    end

    // TDO output multiplexer
    always_ff @(posedge clock) begin
        if (reset) begin
            jtag_TDO <= 1'b0;
        end else if (jtag_tck_falling) begin
            case (tap_state)
                SHIFT_IR: jtag_TDO <= ir_reg[0];
                SHIFT_DR: jtag_TDO <= dr_reg[0];
                default:  jtag_TDO <= 1'b0;
            endcase
        end
    end

    // Serial interface outputs (simplified - just forward DTM register contents)
    assign serial_tl_valid = (dtm_reg[31] && serial_tl_ready);  // Valid when bit 31 is set
    assign serial_tl_bits = dtm_reg;
    assign serial_tl_out_ready = 1'b1;  // Always ready to receive

endmodule