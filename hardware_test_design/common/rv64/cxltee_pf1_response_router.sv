`timescale 1ns/1ps
// One outstanding PF1 read. Request decode is sampled at acceptance; replies
// never depend on the address of a later transaction. Even local zero/status
// responses have one clock of latency. No host write grants trusted authority.
module cxltee_pf1_response_router (
    input logic clk, rst_n,
    input logic host_read, host_write,
    input logic key_hit, control_hit, attest_hit, status_hit,
    input logic reset_write, reset_ready, local_close,
    input logic [63:0] status_data,
    input logic [2:0] backend_wait, backend_valid,
    input logic [2:0][63:0] backend_data,
    output logic [2:0] backend_read, backend_write,
    output logic host_wait, host_valid,
    output logic [63:0] host_data
);
    logic pending;
    logic [1:0] pending_route, route;
    logic backend_selected, issue;
    logic [63:0] response_data;
    logic response_public;

    // Public status is deliberately readable while closed. Other accesses
    // return zero / drop writes, except the existing session-reset request.
    always_comb begin
        route = 2'd0;
        backend_selected = 1'b0;
        if (!status_hit && (!local_close || reset_write)) begin
            if (key_hit) begin route = 2'd0; backend_selected = 1'b1; end
            else if (control_hit) begin route = 2'd1; backend_selected = 1'b1; end
            else if (attest_hit) begin route = 2'd2; backend_selected = 1'b1; end
        end
        issue = rst_n && !pending && !host_valid;
        host_wait = !issue || (reset_write && !reset_ready) ||
                    (backend_selected && backend_wait[route]);
        backend_read = '0;
        backend_write = '0;
        // Do not gate strobes with backend_wait: some backends derive their
        // waitrequest from write. They accept only when their wait is low.
        if (issue && backend_selected && (!reset_write || reset_ready)) begin
            backend_read[route] = host_read;
            backend_write[route] = host_write;
        end
    end

    // Scrub may assert between capture and consumption of a private reply.
    // Mask data immediately, without retracting an accepted completion.
    assign host_data = local_close && !response_public ? 64'b0 : response_data;
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            pending <= 1'b0;
            pending_route <= '0;
            host_valid <= 1'b0;
            response_data <= '0;
            response_public <= 1'b0;
        end else begin
            host_valid <= 1'b0;
            response_data <= '0;
            response_public <= 1'b0;
            if (pending) begin
                // Closing flushes the downstream CDC. Retire its accepted
                // host read exactly once with zero instead of losing it.
                if (local_close || backend_valid[pending_route]) begin
                    pending <= 1'b0;
                    host_valid <= 1'b1;
                    response_data <= local_close ? 64'b0 : backend_data[pending_route];
                end
            end else if (host_read && !host_wait) begin
                if (backend_selected) begin
                    pending <= 1'b1;
                    pending_route <= route;
                end else begin
                    host_valid <= 1'b1;
                    response_public <= status_hit;
                    response_data <= status_hit ? status_data : 64'b0;
                end
            end
        end
    end
endmodule
