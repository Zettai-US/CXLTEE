// reset_sync.sv - Async-assert, sync-deassert reset synchronizer
// Ensures clean reset release aligned to clock edge, preventing
// metastability on reset deassertion.

module reset_sync #(
    parameter STAGES = 3
)(
    input  logic clk,
    input  logic rst_n_async,   // Async assert (active low)
    output logic rst_n_sync     // Sync deassert, async assert
);

    (* altera_attribute = "-name SYNCHRONIZER_IDENTIFICATION FORCED_IF_ASYNCHRONOUS" *)
    logic [STAGES-1:0] sync_chain;

    always_ff @(posedge clk or negedge rst_n_async) begin
        if (!rst_n_async)
            sync_chain <= '0;
        else
            sync_chain <= {sync_chain[STAGES-2:0], 1'b1};
    end

    assign rst_n_sync = sync_chain[STAGES-1];

endmodule
