`timescale 1ns/1ps

// Integration test for the untrusted CXL.mem record boundary.  The vector was
// generated independently with Python cryptography AESGCM using the exact v1
// header/AAD mapping documented by hdm_secure_record_parser.
module tb_hdm_authenticated_decrypt;

    localparam int MAX_RECORD_BYTES = 4096;
    localparam int MAX_WORDS = MAX_RECORD_BYTES / 8;
    localparam int MAX_CHUNKS = MAX_RECORD_BYTES / 64;
    localparam int MAX_CAPTURE_WORDS = MAX_WORDS * 3;
    localparam int CHUNK_INDEX_W = $clog2(MAX_CHUNKS);
    localparam logic [3:0] DECRYPT_ST_WAIT_KEY = 4'd0;
    typedef logic [CHUNK_INDEX_W-1:0] chunk_index_t;

    localparam logic [255:0] K1 =
        256'h37ccdba1d929d6436c16bba5b5ff34deec88ed7df3d15d0f4ddf80c0c731ee1f;

    logic clk = 1'b0;
    always #2 clk = ~clk;

    logic rst_n;
    logic zeroize;
    logic zeroize_done;
    logic clear_error;
    logic keys_valid;
    logic [255:0] k1_key;
    logic session_valid;
    logic session_ready;
    logic [63:0] session_id;
    logic [31:0] epoch;
    logic direction;
    logic [15:0] stream_id;
    logic [63:0] initial_sequence;
    logic in_valid;
    logic in_ready;
    logic [63:0] in_data;
    logic out_valid;
    logic out_ready;
    logic [63:0] out_data;
    logic out_last;
    logic record_accepted;
    logic record_rejected;
    logic [511:0] verified_record_aad;
    logic [95:0] verified_record_nonce;
    logic [15:0] verified_record_length;
    logic fatal_error;
    logic [15:0] error_status;

    hdm_authenticated_decrypt #(
        .MAX_RECORD_BYTES(MAX_RECORD_BYTES)
    ) dut (.*);

    logic [63:0] header [0:7];
    logic [63:0] ciphertext [0:7];
    logic [63:0] plaintext [0:7];
    logic [511:0] max_cipher_chunks [0:MAX_CHUNKS-1];
    logic [63:0] received [0:MAX_CAPTURE_WORDS-1];
    int received_count;
    int accepted_count;
    int rejected_count;
    int errors;

    always_ff @(posedge clk) begin
        if (rst_n) begin
            assert (!(dut.cipher_ram_rd_en && dut.cipher_ram_wr_en))
                else $fatal(1,
                    "ciphertext RAM read/write enables overlapped");
        end
    end

    always_ff @(posedge clk) begin
        if (!rst_n) begin
            received_count <= 0;
            accepted_count <= 0;
            rejected_count <= 0;
        end else begin
            if (out_valid && out_ready) begin
                if (received_count < MAX_CAPTURE_WORDS)
                    received[received_count] <= out_data;
                received_count <= received_count + 1;
            end
            if (record_accepted)
                accepted_count <= accepted_count + 1;
            if (record_rejected)
                rejected_count <= rejected_count + 1;
        end
    end

    task automatic check(input string name, input logic condition);
        if (condition)
            $display("PASS: %s", name);
        else begin
            $display("FAIL: %s", name);
            errors++;
        end
    endtask

    function automatic logic [63:0] max_plaintext_word(input int word_index);
        max_plaintext_word = 64'hc001_0000_0000_0000 |
            ((64'(word_index) >> 3) << 8) | (64'(word_index) & 64'h7);
    endfunction

    function automatic logic [63:0] max_ciphertext_word(input int word_index);
        max_ciphertext_word =
            max_cipher_chunks[word_index / 8][(word_index % 8)*64 +: 64];
    endfunction

    task automatic send_word(input logic [63:0] word);
        @(negedge clk);
        in_data = word;
        in_valid = 1'b1;
        while (!in_ready) @(negedge clk);
        @(posedge clk);
        @(negedge clk);
        in_valid = 1'b0;
    endtask

    task automatic configure;
        while (!session_ready) @(negedge clk);
        session_valid = 1'b1;
        @(posedge clk);
        @(negedge clk);
        session_valid = 1'b0;
    endtask

    task automatic send_record(input logic corrupt_tag);
        for (int i = 0; i < 8; i++)
            send_word(header[i]);
        for (int i = 0; i < 8; i++)
            send_word(ciphertext[i]);
        send_word(64'h18a6fd6f47530a68 ^ {63'h0, corrupt_tag});
        send_word(64'hf0ee51f83b7bd1c1);
    endtask

    task automatic send_max_header;
        for (int i = 0; i < 8; i++) begin
            if (i == 4)
                send_word(64'(MAX_RECORD_BYTES));
            else
                send_word(header[i]);
        end
    endtask

    task automatic send_max_record;
        send_max_header();
        for (int i = 0; i < MAX_WORDS; i++) begin
            send_word(max_ciphertext_word(i));
            if ((i & 7) == 7) begin
                int chunk_index;
                chunk_index = i >> 3;
                check($sformatf("ciphertext chunk %0d is packed bit-exactly",
                                chunk_index),
                      dut.u_ciphertext_chunk_ram.mem[chunk_index] ==
                          max_cipher_chunks[chunk_index]);
                check($sformatf("ciphertext chunk %0d first word matches",
                                chunk_index),
                      dut.u_ciphertext_chunk_ram.mem[chunk_index][63:0] ==
                          max_ciphertext_word(chunk_index*8));
                check($sformatf("ciphertext chunk %0d last word matches",
                                chunk_index),
                      dut.u_ciphertext_chunk_ram.mem[chunk_index][511:448] ==
                          max_ciphertext_word(chunk_index*8+7));
            end
        end
        send_word(64'h5d3b17fccffeeba0);
        send_word(64'h2dd076a34f1980f8);
    endtask

    task automatic wait_for_max_record(
        input string ctx,
        input int output_base,
        input int accepted_base
    );
        logic all_cipher_chunks_zero;

        wait (accepted_count == accepted_base + 1);
        wait (received_count == output_base + MAX_WORDS);
        repeat (3) @(posedge clk);
        check({ctx, ": accepted exactly once"},
              accepted_count == accepted_base + 1);
        check({ctx, ": emits all 4096 bytes"},
              received_count == output_base + MAX_WORDS);
        for (int i = 0; i < MAX_WORDS; i++)
            check($sformatf("%s: plaintext word %0d matches", ctx, i),
                  received[output_base+i] == max_plaintext_word(i));
        all_cipher_chunks_zero = 1'b1;
        for (int i = 0; i < MAX_CHUNKS; i++)
            all_cipher_chunks_zero &=
                dut.u_ciphertext_chunk_ram.mem[i] == '0;
        check({ctx, ": consume-time erase clears all 64 chunks"},
              all_cipher_chunks_zero);
    endtask

    task automatic hold_zeroize_and_recover_max(
        input string ctx,
        input int occupied_chunks,
        input int accepted_base,
        input chunk_index_t last_occupied_chunk,
        input logic zeroize_already_asserted
    );
        int scrub_cycles;
        int ready_wait_cycles;
        int output_base;
        logic held_fail_closed;
        logic saw_scrub;
        logic parser_record_ready_before;
        logic parser_cipher_ready_before;
        logic parser_tag_ready_before;
        logic gate_data_valid_before;
        chunk_index_t previous_scrub_index;

        // Let controls driven by the preceding configuration/stream edge
        // settle before taking the pre-assertion reference sample.
        #1;
        parser_record_ready_before = dut.parser_record_ready;
        parser_cipher_ready_before = dut.parser_cipher_ready;
        parser_tag_ready_before = dut.parser_tag_ready;
        gate_data_valid_before = dut.gate_data_valid;
        if (!zeroize_already_asserted) begin
            in_valid = 1'b1;
            zeroize = 1'b1;
        end
        #1;
        check({ctx, ": held zeroize closes ingress"}, !in_ready);
        check({ctx, ": held zeroize suppresses output"}, !out_valid);
        check({ctx, ": held zeroize emits no acceptance"},
              accepted_count == accepted_base && !record_accepted);
        if (!zeroize_already_asserted) begin
            check({ctx, ": raw zeroize does not directly drive AES"},
                  !dut.u_k1_decrypt.zeroize);
            check({ctx, ": raw zeroize does not directly drive parser"},
                  !dut.u_parser.zeroize);
            check({ctx, ": raw zeroize does not directly drive release gate"},
                  !dut.u_release_gate.zeroize);
            check({ctx, ": raw zeroize creates no unacknowledged parser fire"},
                  !in_ready && !dut.parser_in_valid);
            check({ctx, ": parser record control waits for local capture"},
                  dut.parser_record_ready == parser_record_ready_before);
            check({ctx, ": parser cipher control waits for local capture"},
                  dut.parser_cipher_ready == parser_cipher_ready_before);
            check({ctx, ": parser tag control waits for local capture"},
                  dut.parser_tag_ready == parser_tag_ready_before);
            check({ctx, ": release data control waits for local capture"},
                  dut.gate_data_valid == gate_data_valid_before);
        end

        // Move beyond the assertion edge so all nonblocking scrub-state
        // updates are visible before sampling zeroize_done.
        @(posedge clk);
        @(negedge clk);
        check({ctx, ": registered zeroize reaches AES after capture"},
              dut.u_k1_decrypt.zeroize);
        check({ctx, ": registered zeroize reaches parser after capture"},
              dut.u_parser.zeroize);
        check({ctx, ": registered zeroize reaches release gate after capture"},
              dut.u_release_gate.zeroize);
        check({ctx, ": registered request closes parser child controls"},
              !dut.parser_in_valid && !dut.parser_record_ready &&
              !dut.parser_cipher_ready && !dut.parser_tag_ready);
        check({ctx, ": registered request closes release child controls"},
              !dut.gate_data_valid);
        in_valid = 1'b0;
        scrub_cycles = 0;
        held_fail_closed = 1'b1;
        saw_scrub = 1'b0;
        previous_scrub_index = '0;
        while (!zeroize_done && scrub_cycles < MAX_CHUNKS + 16) begin
            if (dut.cipher_scrub_active) begin
                if (saw_scrub)
                    check({ctx, ": ciphertext scrub index advances monotonically"},
                          dut.cipher_scrub_index ==
                              previous_scrub_index + 1'b1);
                else
                    check({ctx, ": ciphertext scrub starts at index zero"},
                          dut.cipher_scrub_index == '0);
                previous_scrub_index = dut.cipher_scrub_index;
                saw_scrub = 1'b1;
            end
            if (dut.cipher_ram_wr_en)
                scrub_cycles++;
            held_fail_closed &= !in_ready && !out_valid &&
                accepted_count == accepted_base && !record_accepted;
            @(posedge clk);
            @(negedge clk);
        end
        check({ctx, ": scrub remains fail closed"}, held_fail_closed);
        check({ctx, ": held scrub reaches zeroize_done"}, zeroize_done);
        check($sformatf("%s: held scrub does not finish early (cycles=%0d occupied=%0d)",
                        ctx, scrub_cycles, occupied_chunks),
              scrub_cycles + 1 >= occupied_chunks);
        check({ctx, ": held scrub is chunk bounded"},
              scrub_cycles <= occupied_chunks + 2);

        repeat (32) begin
            @(negedge clk);
            check({ctx, ": remains fail closed beyond zeroize_done"},
                  zeroize_done && !in_ready && !out_valid &&
                  accepted_count == accepted_base && !record_accepted);
            check({ctx, ": held level does not restart ciphertext scrub"},
                  !dut.cipher_scrub_active && dut.cipher_scrub_index == '0);
        end
        check({ctx, ": held zeroize parks decrypt in WAIT_KEY"},
              dut.state == DECRYPT_ST_WAIT_KEY);
        check({ctx, ": held zeroize suppresses AES key presentation"},
              !dut.aes_key_valid);

        if (occupied_chunks != 0) begin
            check({ctx, ": held scrub clears occupied boundary chunks"},
                  dut.u_ciphertext_chunk_ram.mem[0] == '0 &&
                  dut.u_ciphertext_chunk_ram.mem[31] == '0 &&
                  dut.u_ciphertext_chunk_ram.mem[last_occupied_chunk] == '0);
        end

        @(negedge clk);
        zeroize = 1'b0;
        #1;
        check({ctx, ": release is captured before presenting AES key"},
              !dut.aes_key_valid);
        @(posedge clk);
        @(negedge clk);
        check({ctx, ": registered release presents the held-valid AES key"},
              dut.aes_key_valid);

        ready_wait_cycles = 0;
        while (!session_ready && ready_wait_cycles < 128) begin
            @(negedge clk);
            ready_wait_cycles++;
        end
        check({ctx, ": release completes key expansion"}, session_ready);
        if (session_ready) begin
            configure();
            output_base = received_count;
            send_max_record();
            wait_for_max_record({ctx, ": fresh maximum record"},
                                output_base, accepted_base);
        end
    endtask

    task automatic reset_and_configure;
        rst_n = 1'b0;
        repeat (5) @(posedge clk);
        rst_n = 1'b1;
        repeat (2) @(posedge clk);
        configure();
    endtask

    initial begin
        header[0] = 64'h0000080143584c54;
        header[1] = 64'h1122334455667788;
        header[2] = 64'h0000246801020304;
        header[3] = 64'h0000000000000005;
        header[4] = 64'h0000000000000040;
        header[5] = 64'h0000000000000005;
        header[6] = 64'h0000000001020304;
        header[7] = 64'h0000000000000000;

        ciphertext[0] = 64'hfde7ec841fab6ca5;
        ciphertext[1] = 64'hc97d54707cd3614a;
        ciphertext[2] = 64'h563cdfe278defe2b;
        ciphertext[3] = 64'h92b7f0fb006ef254;
        ciphertext[4] = 64'hdda69515c9fd568a;
        ciphertext[5] = 64'h2cb511f593d68247;
        ciphertext[6] = 64'h6c0b14b01049605f;
        ciphertext[7] = 64'h22504bf4ed4626c7;

        max_cipher_chunks[0] = 512'hdd6f76c8d67c1ff89b3c2184237b5169c39a3cd9b8fcab6a3a81b031eadf77ae4da8ede71b74eb4f812bcaf66bccef390672597c77d968433ae0e9801ca96da5;
        max_cipher_chunks[1] = 512'h7b7785d1065a32b4b41a4c8e4c11116dbceeec9560be5d2de2827448ca571df887101b8b57811ba6d1c7e0fec492bf6cbe9cacb6a5dedcc331cdf37e22113a00;
        max_cipher_chunks[2] = 512'h98f8ff7252e1bfee2cdab18c9b775fb372337e203f057df26636d00be0af9da5cb750add621178110565bd484dfbdcf28620daaecd583b0426af0facf6bae194;
        max_cipher_chunks[3] = 512'h894094e8e424f8f2f16e439210b415750b71df9ba1b6325c71b78ae3345ed2d89b37299e3864c1caf65efdd0a5457ecf635755b77626c2cf8ca8706d84e8408b;
        max_cipher_chunks[4] = 512'hb6e7207a775861ed2bcc0d64a862924bdfa03697f25ed19c5de3aa9c673a7502b39138e7ff1b3095ec7619688a383d4eb75e243300ddb629b1048caf626f1292;
        max_cipher_chunks[5] = 512'h58513a4eacac6d1e97888cdc07daa803f1546b35c6ef500bef6351c367d3280a2fd01ee2eb5ec62cc15f7c06a5969fd609b4fd17c96d7ebba9a1a83ea6d7db63;
        max_cipher_chunks[6] = 512'h648fef1ac5fcc8ed128d38a478367d251785a762a97cabd77399653e527d32bd9abb57264491c0279d677f8e184a2aba8357b559b19d1871d08f2f44a9f251af;
        max_cipher_chunks[7] = 512'h78d8a5c5b984995538de879c23074bd6d372a29626ff153be2d518d8b6dc2b0ceccf22c7b4012325799609b366e13f8ef5cfbde666737f2c1281616b72c471f9;
        max_cipher_chunks[8] = 512'h56ed06aaff0a9963d24504cbe7c5335353fd251030df0cc691bb89d9f29027b2effe009cabe30e9ba90481771c31945509201e05549c11e2a3795020aa05a4b1;
        max_cipher_chunks[9] = 512'h120bfa74edc1b32e022d6c53e0fbf83967f9583dced433c623e5856d50268370a8ee4a7a43e1288ae65d52b13930fd1dd0377939533c556f17b0d7c2a120147c;
        max_cipher_chunks[10] = 512'he77b5d8aa2facebdc3f7aa820d0477fceae30bf538b7f0cf4b411985278dcd607d79bbbeb3160044b2f7956c3ea107ca0fdde2e13e7ad9a979a9f8e2d7daa77f;
        max_cipher_chunks[11] = 512'hcd3f4ca21bc4836d8d26ca9a61a9b82bf8a348f3e0a2e7dc9b60b015a9d886757cd2d2d0d55b113d6405296cb21298d89089b95a4be9e547ddd43f7bac2d9f2b;
        max_cipher_chunks[12] = 512'h815504de52f1a173a7457d9ffd696b3e7643e70d140b3b57c74e6a2f4c8dc5cd77e8287695e56b65d79eeb46e0cbc48dc3fc7d56c181a15cfd17516d9dc00ff0;
        max_cipher_chunks[13] = 512'h61357f511d07c03db2a75a471d093589309fbdc9820a28c800ce6e607032c6c65ff8b0e46933c68dfa28e0ad11b371ea110ad16a4ab048086869d1d399e64038;
        max_cipher_chunks[14] = 512'h9bc2f0c411edb170eb0cb7e379a72b98c92a3eb8d46efdb271de019203f35d6bab3ef1cc078cd961b7a236916bb9ef7dfc1d9231cc7e3e87bd3e4a82c3d0fab6;
        max_cipher_chunks[15] = 512'hada5b37e30576ceff62263d04f791fa50023296633f76c4b5a27a3e0cc4f86287953d948f94f63a85ec3a8cfbac40ce561486b305205fda7b9a5e54810a40688;
        max_cipher_chunks[16] = 512'hbae8732f03c720f597d2f69682da40931a956e8c34acdd00982e3daa4008e3af09d47a0555f69fb6a64078413d74610df9564a1f5340fd267ddff62a65c4c33d;
        max_cipher_chunks[17] = 512'h55ec6cb841cb003e63293f01aff76de449c42afea2020c0d521ae4198f197fb513459695b4a98b67c497e9ef4f6e1ebe6ebbef0c2251b69230e13b4ef205d0e9;
        max_cipher_chunks[18] = 512'h93c45b9ea5e1d1d72159fa6d52e499df8dcdf0b6e47d7f0118e21f8b4d96995d00c2836ad7f67ec3576a13a953ce01bbb3f8bb622aa4cfdd6ebe86ec3fc57ff8;
        max_cipher_chunks[19] = 512'hf1242bbd42cbddb97671cd7882387de9c3e364dd8afe4a08df0aa96343ead91ae5422ef91d05f7843142258e913d95aa1017efc5d6b25f4121762a229ae208b5;
        max_cipher_chunks[20] = 512'h79facdd0581c0080b6a3e1cda2bafa6a624061770fae0222a6e76a15d174b481036ef1e1344228fbd8a73692c2900becd700e53ebbed1dc144f9a22d5f043bb8;
        max_cipher_chunks[21] = 512'h86ef7f797d2049f8e09d0744cb2ef30e77632180d092f9564c93393887b7bce9b8d3029674bfdb78ed3751907db9164199caa6d118bfd9f34d28838657cc7e70;
        max_cipher_chunks[22] = 512'hc203bb45277afcaa467781380b4bb5b4395f98cfc2d5208e3c425806753c0e8e4292337415293ca0aa4cf6cc071ef8e0c352b99d57917a64f12d3cf5ae060e68;
        max_cipher_chunks[23] = 512'hc30d5d4b691ed4416c968d651394f38da52ebefe14937b4abfceafb9539b5b0cfb47f719ffdfcf8744a1b55986c1716d004ef339cadd2c30d3b3f5334b176d76;
        max_cipher_chunks[24] = 512'h9fddda67b7d485d5c536615568992c4544e2ddbf32086b63702033747423274bfea679f82b63fd36eb5bcdad2a59ba7b2bf054405e92b7ec734cba717853c3c7;
        max_cipher_chunks[25] = 512'hfe50b5db1a22d8a84fe2fdfbd1fd6cf11b8ac6e7e2f139882fa946e71800d6d897f29c544b46b7366fc0f39768ebb3b9e8a096c92667eb1be43e9a2451c79276;
        max_cipher_chunks[26] = 512'h77fdcd3077b848bdc229ca28b355a054b4d25cc5742c033e919196678f32cfaa8196f2e39e7c90fbc097dc6a8f1d81aaf0a2fcde0fae0dd65797b975be72ab78;
        max_cipher_chunks[27] = 512'ha9053369bd9a3adf1054e33deeafa4656891478ec7af6617aeb7fa56b8becfae7655f3cf3d8c122decceec86ef1a208995809339f4bb54a640e0020756677f5b;
        max_cipher_chunks[28] = 512'hbb8786f49e7dbef255c115a45aff5e2ac516dc3ca1c3f51d20b80ec7b7f82f556b52a9a6d4cc211cc2992c668dbc82db6fb75eb4eb533a74509e147a254b5caf;
        max_cipher_chunks[29] = 512'hf5ee816d45fb903e69ef7cc8b8a589b2ec0cc5ea3cbc0000cff91e92910245045aef558639090577606212bd62bae82d28e039b34c7c94722f238baf5ae7d0c3;
        max_cipher_chunks[30] = 512'h3c2cc9a35d0f6c28345624cceb8b38b4c9662e509dfe3a9b2cbabca541b7e1d5c13b2d84de71ef33754d286031fad668b68a31b9aaa1c8aa1117204b4806fe8b;
        max_cipher_chunks[31] = 512'h6abbc5f581261271b23e6c755dd1d4b233ffee1856c4920c98b131f352c3f27a0b3f4f8a82f884f88b4291a2d91ea85f11a0f9d522ab56b5fb69de0d5da12963;
        max_cipher_chunks[32] = 512'h5f19882fd29f1139b4df42b394c17ceec204ce81e9ee078361a2ef2280b386962e8f0584d9879b1948c00dbff7bbdc761aa308f567d47dd090ffa36ae0559733;
        max_cipher_chunks[33] = 512'haf18002c4187f174b43e161bf9e60761e9023dbdec391f723d1b8d69eff811fd172f607e2a34587ffce3587e10db14eb7ef0efab428ade5a14b4c2bef779c81a;
        max_cipher_chunks[34] = 512'h63adb45a7b2c702e40e5b3e8c60fdc83d24d58f8cacb5a28935e639aca9a73e9c417d9af624044e918e17ac49f564513fd9da8bd63b854ea45c4d4317c664d4c;
        max_cipher_chunks[35] = 512'hf4fafd60ef984cc4128c478449cc506b54fb6cc40d2d3445e7eb164a2175ac9668c1a74d92fa76eddb2ff081637db582ff76dd34faa39b08a02fc73b254c3c5e;
        max_cipher_chunks[36] = 512'h0c738258af4dddc98c4d5159a6eadeec0ae7e8d982dd5d3613af5a1454c0c2d6708638f68f37d2df46233bf780030fe0de12c3db86158c1edb83cd86907f929f;
        max_cipher_chunks[37] = 512'h5c296f0a177d8c769ee10b2d9aaab713fa1e979101ee0dc60c990788b9ee0d73942eae0394014fe26697a22c1dfb915c859714058b61722c53e8fa56a0bdc1cd;
        max_cipher_chunks[38] = 512'h3f4568972da22a3e9fc52b99719203a52d8a15a02fa7389c8a611dd60b485286a0c48b325e7f7e15a97cd427b67e04513648bdfa0a07af65c2b109c7d50d303c;
        max_cipher_chunks[39] = 512'h33a14ef0d5c77bd1c083c64d7ef5d23a5e9567004ce7394f54a00e787e1bda30d4a7e3413dd8a1e5019a707542fc84c95467ad0129a1229fc8de530a9fb2940c;
        max_cipher_chunks[40] = 512'h74d1f04b66ef14827f6c5be4afb43aa1de71e2269fa3ffe48a0e1aaedb9e3595e9342fbd70a6c3ce5ad920f08a007b85e53f0952fa22e7e499a250dec5004607;
        max_cipher_chunks[41] = 512'hb117122dc83bacccbda51d40ed86ee26e5f3c68ecb0f14ddb9e5284c32c79fa7292e6a0783f17682ca6d439bfbb22f34bc1f61f6ef1b0a9817aea4c2034b5ccb;
        max_cipher_chunks[42] = 512'h410115cad7e40c9d8c5402a8156fcbd685eda0ef5515f0607bb4193f1b8a00137203555277c1e3f25ff98f812ccad256ffb1148742dcf19c4d78489fc2fcec9f;
        max_cipher_chunks[43] = 512'ha1c7a088c60c9c8a7fb346f33177fb9729e85d083912f8299928576968447342ca019eee69d17deffd0256ed18cee065f1e486c456654460cc5f02763bc89190;
        max_cipher_chunks[44] = 512'h3463eaabab8abd98243e1fbd21e2290b5a51e28d349fb3833a01c9993f9ab202b8f2dde2ca75b78b874f822763214ccbf944c1187bcb9bdf82eb484d15b3baec;
        max_cipher_chunks[45] = 512'h1389c3f1ab5ce7be0e3a2126b3839badfad124c56fe8cd53fc13f9533951472c9ef33c3d2a5078cbc1629b81c77aad5e0fe5c583660fa43708dee19809607893;
        max_cipher_chunks[46] = 512'hd0f0b7b0be5c7f567951be9e202b68220fc63fc062182d2aff65dd6736491fc79f1114410fb831a215779b320bd4dffbc814d559e55d56fd36127114f89826b0;
        max_cipher_chunks[47] = 512'h85560262c92a004b1a9f1446f9ac28a9161cd88c478e35ee02bfc69c01df5c222b6d6baff6333a211a5dc8b0afc625eaea649c2240692a0b79f7d9954554fcfb;
        max_cipher_chunks[48] = 512'h8ebd703c6ac2e88d0419d4894126c644323a800a66c882c7e9942411bee7b45c0d981d626b5cc8f4ac617552a468bf020c7976be0801e536db819b6bc207e3f3;
        max_cipher_chunks[49] = 512'h76f4dfe4a5189f0564a8bf4d5bb995f85ee37aa2d760ea3ba3d42f72e7c6dae600852f091008ff616ffbf91ed6e7fa11d5d341efa445ebd0210382a00974b595;
        max_cipher_chunks[50] = 512'h1d89b3243d5cd3b13a05f614c4c9f835e337a364258804d320b213d438985b6c5fff71758b9612d80d71a6d23a741a0feea4aae0640b591ce96190d24f2f388e;
        max_cipher_chunks[51] = 512'h4be4f94ca9b533a223d7554f6337c406080593942ed984e58902662bb0a7a70aff9eda8d41092c56c02799e6b93ee59b23d586b40212f19b602f2ec454f5f2dc;
        max_cipher_chunks[52] = 512'h8b5699b6b8dea2c22d16b1601c58d8618bea1e562f59461a51efc1e50809fd8455ea7976a1fad3c83071373fe1062426369d15ae4a49fd14ecc1781bfefcc3b3;
        max_cipher_chunks[53] = 512'haf1c6621adec24f41c5a4c79007f662ce4fa56c869bf108c5dffe2b633a9f3a463cb24570e5385703b46ef3150ed0731818d37185a2fbd1fa8d118ee540b1b34;
        max_cipher_chunks[54] = 512'h92085d2c005f95d8fb096667bd027130151debb00887317e89bbdce072f1ed15880341886937f056d4ab750815e16890040105747c1c41601f2159a2beea7bfb;
        max_cipher_chunks[55] = 512'h63cd4ebfc8f444df7e316fdc58581d5b662361234550e347f6c4d2c2ece82a9e1774b232ea94b638a50a004b789820cfed22f75ea590f1efc75b6af1f3805d25;
        max_cipher_chunks[56] = 512'h46eee5b597c759d0184e3b0a28a65625e09211c780991aa3f68e4ef92d7da1e63fb890f44b38abe1ef273d753d3ead1ff57a17f3c3afca2224744a3d351a60db;
        max_cipher_chunks[57] = 512'h925cc077bf985fc0474d529d32e2a61666fe13a7f3c564f9c97b52c7c92ed9884cc5d974d3cb9581142f47d959c3a6d0f65189b863506f7bdf8ba47eeff312cf;
        max_cipher_chunks[58] = 512'hae31a54fedd77f53d776c81db058475f813cd8cab2adb8114875fd99259a9b30f74b8929f155bc37a5ca0cbbae8ea1cfa3f8d201bb574b29e78c156bd8974f6c;
        max_cipher_chunks[59] = 512'h3e23d26c553cfdf856464c6ef5d843cafdf96cbe8d1c4c38dcb3380e6d181c305398d8acb5c2190a1b50a0000423b3512ccfd4850a386d81245fd40235eb6a38;
        max_cipher_chunks[60] = 512'h541e8c3cb3aeb1ee18a47b5b1349d29617763ea39b1cf4f552e2af4f0d9570fed107c4827bf73c7d8a4acb92a1736f6e86b491ee2424a026bd74ffd6ac0045e2;
        max_cipher_chunks[61] = 512'h200f92aea63ddaeea2fd51b99c1e14ed7e3a5bb5816780b1b6bd4ffd06be6eb846855974abeb975cf9cdf03ae9af57d0350722655aef7a56174e2730d7a80582;
        max_cipher_chunks[62] = 512'h56d3d2de267bd200f57ff27cba95da86ce030184ed14f25ad5b344612db58fb9f9edb1d7532feb5791f0520f784061b9c88dce63ad7c43d7956482a3ba2138b1;
        max_cipher_chunks[63] = 512'h635b198b053a51b748c98fcde80b1163709b6a1bcd8f84ad3659d0c3a7c7094d4519b0487b5a23a7958dbe9b8a523d7f0479342cdd06d2c4ea671ee20af045b7;

        plaintext[0] = 64'h0706050403020100;
        plaintext[1] = 64'h0f0e0d0c0b0a0908;
        plaintext[2] = 64'h1716151413121110;
        plaintext[3] = 64'h1f1e1d1c1b1a1918;
        plaintext[4] = 64'h2726252423222120;
        plaintext[5] = 64'h2f2e2d2c2b2a2928;
        plaintext[6] = 64'h3736353433323130;
        plaintext[7] = 64'h3f3e3d3c3b3a3938;

        rst_n = 1'b0;
        zeroize = 1'b0;
        clear_error = 1'b0;
        keys_valid = 1'b1;
        k1_key = K1;
        session_valid = 1'b0;
        session_id = 64'h1122334455667788;
        epoch = 32'h01020304;
        direction = 1'b0;
        stream_id = 16'h1234;
        initial_sequence = 64'd5;
        in_valid = 1'b0;
        in_data = 64'h0;
        out_ready = 1'b1;
        received_count = 0;
        accepted_count = 0;
        rejected_count = 0;
        errors = 0;

        reset_and_configure();
        send_record(1'b0);
        check("next record is backpressured during authentication", !in_ready);
        wait (accepted_count == 1);
        wait (received_count == 8);
        repeat (3) @(posedge clk);
        check("valid record accepted exactly once", accepted_count == 1);
        check("valid record emits exactly eight words", received_count == 8);
        for (int i = 0; i < 8; i++)
            check($sformatf("plaintext word %0d matches", i), received[i] == plaintext[i]);
        check("valid record is not rejected", rejected_count == 0);
        check("valid record leaves no error", error_status == 16'h0);

        // Reset back to the same session/sequence and corrupt one tag bit.
        reset_and_configure();
        send_record(1'b1);
        wait (rejected_count == 1);
        repeat (120) @(posedge clk);
        check("bad tag rejected exactly once", rejected_count == 1);
        check("bad tag releases zero plaintext words", received_count == 0);
        check("authentication error is sticky", error_status[8]);
        check("parser did not lose framing", !fatal_error);

        // Even an empty decrypt buffer must not let held-valid key material
        // escape the zeroize boundary or strand key expansion.
        reset_and_configure();
        hold_zeroize_and_recover_max("held zeroize with 0 occupied chunks",
                                     0, 0, 0, 1'b0);

        // Cancel before the eighth word of chunk 63 can commit. Only the 63
        // complete ciphertext chunks may extend the scrub interval. Chunk 62
        // is the last occupied entry and must be explicitly observed erased.
        reset_and_configure();
        send_max_header();
        for (int i = 0; i < MAX_WORDS-1; i++)
            send_word(max_ciphertext_word(i));
        hold_zeroize_and_recover_max(
            "held zeroize while packing chunk 63",
            MAX_CHUNKS-1, 0, chunk_index_t'(MAX_CHUNKS-2), 1'b0);

        // Cancel after the first ciphertext fetch has been selected but
        // before its synchronous RAM result may be latched or sent to AES.
        reset_and_configure();
        send_max_record();
        wait (dut.aes_aad_fire && dut.aad_index == 3'd3);
        @(posedge clk);
        @(negedge clk);
        check("ciphertext synchronous read is pending before cancel",
              dut.cipher_ram_rd_en && !dut.cipher_ram_wr_en);
        hold_zeroize_and_recover_max(
            "held zeroize while ciphertext read is pending",
            MAX_CHUNKS, 0, chunk_index_t'(MAX_CHUNKS-1), 1'b0);

        // Reach the explicit latch/consume state, then assert zeroize before
        // its active edge. Registered local cancellation may allow this
        // already-selected consume-time erase, but no public result may leak
        // and the occupied high-water must still be scrubbed before ack.
        reset_and_configure();
        send_max_record();
        wait (dut.cipher_ram_rd_en && !dut.cipher_ram_wr_en);
        @(posedge clk);
        @(negedge clk);
        check("decrypt reaches ST_LATCH_CIPHER before exact-edge cancel",
              dut.state == 4'd7);
        zeroize = 1'b1;
        #1;
        check("ST_LATCH_CIPHER zeroize immediately suppresses public output",
              !out_valid && !record_accepted);
        hold_zeroize_and_recover_max(
            "held zeroize exactly at ST_LATCH_CIPHER",
            MAX_CHUNKS, 0, chunk_index_t'(MAX_CHUNKS-1), 1'b1);

        if (errors == 0) begin
            $display("ALL hdm_authenticated_decrypt TESTS PASSED");
        end else begin
            $display("%0d hdm_authenticated_decrypt TESTS FAILED", errors);
            $fatal(1, "hdm_authenticated_decrypt regression failed");
        end
        $finish;
    end

    initial begin
        #400000;
        $fatal(1, "TIMEOUT");
    end

endmodule
