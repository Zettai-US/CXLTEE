// AES-GCM-256 Encryption Engine for CXL TEE
// Single-module implementation with 512-bit datapath (4 parallel AES blocks)
// Supports both encryption and decryption with authentication
//
// Standards: NIST SP 800-38D (GCM), FIPS 197 (AES)

module aes_gcm_256 #(
    parameter DATA_WIDTH = 512,    // CXL data width (4 x 128-bit AES blocks)
    parameter KEY_WIDTH  = 256,    // AES-256
    parameter IV_WIDTH   = 96,     // Standard GCM IV
    parameter TAG_WIDTH  = 128     // Authentication tag
)(
    input  logic                    clk,
    input  logic                    rst_n,

    // Control interface
    input  logic                    start,          // Start operation
    input  logic                    encrypt,        // 1=encrypt, 0=decrypt
    output logic                    ready,          // Ready for new operation
    output logic                    done,           // Operation complete
    output logic                    auth_fail,      // Authentication failed (decrypt only)

    // Key and IV
    input  logic [KEY_WIDTH-1:0]    key,
    input  logic                    key_valid,      // Load new key (triggers key expansion)
    input  logic [IV_WIDTH-1:0]     iv,

    // Data interface (512-bit = 4 AES blocks)
    input  logic [DATA_WIDTH-1:0]   data_in,
    input  logic                    data_valid,
    input  logic                    data_last,      // Last data block
    output logic [DATA_WIDTH-1:0]   data_out,
    output logic                    data_out_valid,

    // Additional Authenticated Data (AAD) - not encrypted, but authenticated
    input  logic [127:0]            aad,
    input  logic                    aad_valid,
    input  logic                    aad_last,

    // Authentication tag
    output logic [TAG_WIDTH-1:0]    tag_out,        // Generated tag (encrypt)
    input  logic [TAG_WIDTH-1:0]    tag_in,         // Expected tag (decrypt)
    output logic                    tag_valid
);

    // =========================================================================
    // AES S-Box (SubBytes lookup table)
    // =========================================================================
    // Forward S-box for encryption
    logic [7:0] sbox [0:255];
    initial begin
        sbox[8'h00]=8'h63; sbox[8'h01]=8'h7c; sbox[8'h02]=8'h77; sbox[8'h03]=8'h7b;
        sbox[8'h04]=8'hf2; sbox[8'h05]=8'h6b; sbox[8'h06]=8'h6f; sbox[8'h07]=8'hc5;
        sbox[8'h08]=8'h30; sbox[8'h09]=8'h01; sbox[8'h0a]=8'h67; sbox[8'h0b]=8'h2b;
        sbox[8'h0c]=8'hfe; sbox[8'h0d]=8'hd7; sbox[8'h0e]=8'hab; sbox[8'h0f]=8'h76;
        sbox[8'h10]=8'hca; sbox[8'h11]=8'h82; sbox[8'h12]=8'hc9; sbox[8'h13]=8'h7d;
        sbox[8'h14]=8'hfa; sbox[8'h15]=8'h59; sbox[8'h16]=8'h47; sbox[8'h17]=8'hf0;
        sbox[8'h18]=8'had; sbox[8'h19]=8'hd4; sbox[8'h1a]=8'ha2; sbox[8'h1b]=8'haf;
        sbox[8'h1c]=8'h9c; sbox[8'h1d]=8'ha4; sbox[8'h1e]=8'h72; sbox[8'h1f]=8'hc0;
        sbox[8'h20]=8'hb7; sbox[8'h21]=8'hfd; sbox[8'h22]=8'h93; sbox[8'h23]=8'h26;
        sbox[8'h24]=8'h36; sbox[8'h25]=8'h3f; sbox[8'h26]=8'hf7; sbox[8'h27]=8'hcc;
        sbox[8'h28]=8'h34; sbox[8'h29]=8'ha5; sbox[8'h2a]=8'he5; sbox[8'h2b]=8'hf1;
        sbox[8'h2c]=8'h71; sbox[8'h2d]=8'hd8; sbox[8'h2e]=8'h31; sbox[8'h2f]=8'h15;
        sbox[8'h30]=8'h04; sbox[8'h31]=8'hc7; sbox[8'h32]=8'h23; sbox[8'h33]=8'hc3;
        sbox[8'h34]=8'h18; sbox[8'h35]=8'h96; sbox[8'h36]=8'h05; sbox[8'h37]=8'h9a;
        sbox[8'h38]=8'h07; sbox[8'h39]=8'h12; sbox[8'h3a]=8'h80; sbox[8'h3b]=8'he2;
        sbox[8'h3c]=8'heb; sbox[8'h3d]=8'h27; sbox[8'h3e]=8'hb2; sbox[8'h3f]=8'h75;
        sbox[8'h40]=8'h09; sbox[8'h41]=8'h83; sbox[8'h42]=8'h2c; sbox[8'h43]=8'h1a;
        sbox[8'h44]=8'h1b; sbox[8'h45]=8'h6e; sbox[8'h46]=8'h5a; sbox[8'h47]=8'ha0;
        sbox[8'h48]=8'h52; sbox[8'h49]=8'h3b; sbox[8'h4a]=8'hd6; sbox[8'h4b]=8'hb3;
        sbox[8'h4c]=8'h29; sbox[8'h4d]=8'he3; sbox[8'h4e]=8'h2f; sbox[8'h4f]=8'h84;
        sbox[8'h50]=8'h53; sbox[8'h51]=8'hd1; sbox[8'h52]=8'h00; sbox[8'h53]=8'hed;
        sbox[8'h54]=8'h20; sbox[8'h55]=8'hfc; sbox[8'h56]=8'hb1; sbox[8'h57]=8'h5b;
        sbox[8'h58]=8'h6a; sbox[8'h59]=8'hcb; sbox[8'h5a]=8'hbe; sbox[8'h5b]=8'h39;
        sbox[8'h5c]=8'h4a; sbox[8'h5d]=8'h4c; sbox[8'h5e]=8'h58; sbox[8'h5f]=8'hcf;
        sbox[8'h60]=8'hd0; sbox[8'h61]=8'hef; sbox[8'h62]=8'haa; sbox[8'h63]=8'hfb;
        sbox[8'h64]=8'h43; sbox[8'h65]=8'h4d; sbox[8'h66]=8'h33; sbox[8'h67]=8'h85;
        sbox[8'h68]=8'h45; sbox[8'h69]=8'hf9; sbox[8'h6a]=8'h02; sbox[8'h6b]=8'h7f;
        sbox[8'h6c]=8'h50; sbox[8'h6d]=8'h3c; sbox[8'h6e]=8'h9f; sbox[8'h6f]=8'ha8;
        sbox[8'h70]=8'h51; sbox[8'h71]=8'ha3; sbox[8'h72]=8'h40; sbox[8'h73]=8'h8f;
        sbox[8'h74]=8'h92; sbox[8'h75]=8'h9d; sbox[8'h76]=8'h38; sbox[8'h77]=8'hf5;
        sbox[8'h78]=8'hbc; sbox[8'h79]=8'hb6; sbox[8'h7a]=8'hda; sbox[8'h7b]=8'h21;
        sbox[8'h7c]=8'h10; sbox[8'h7d]=8'hff; sbox[8'h7e]=8'hf3; sbox[8'h7f]=8'hd2;
        sbox[8'h80]=8'hcd; sbox[8'h81]=8'h0c; sbox[8'h82]=8'h13; sbox[8'h83]=8'hec;
        sbox[8'h84]=8'h5f; sbox[8'h85]=8'h97; sbox[8'h86]=8'h44; sbox[8'h87]=8'h17;
        sbox[8'h88]=8'hc4; sbox[8'h89]=8'ha7; sbox[8'h8a]=8'h7e; sbox[8'h8b]=8'h3d;
        sbox[8'h8c]=8'h64; sbox[8'h8d]=8'h5d; sbox[8'h8e]=8'h19; sbox[8'h8f]=8'h73;
        sbox[8'h90]=8'h60; sbox[8'h91]=8'h81; sbox[8'h92]=8'h4f; sbox[8'h93]=8'hdc;
        sbox[8'h94]=8'h22; sbox[8'h95]=8'h2a; sbox[8'h96]=8'h90; sbox[8'h97]=8'h88;
        sbox[8'h98]=8'h46; sbox[8'h99]=8'hee; sbox[8'h9a]=8'hb8; sbox[8'h9b]=8'h14;
        sbox[8'h9c]=8'hde; sbox[8'h9d]=8'h5e; sbox[8'h9e]=8'h0b; sbox[8'h9f]=8'hdb;
        sbox[8'ha0]=8'he0; sbox[8'ha1]=8'h32; sbox[8'ha2]=8'h3a; sbox[8'ha3]=8'h0a;
        sbox[8'ha4]=8'h49; sbox[8'ha5]=8'h06; sbox[8'ha6]=8'h24; sbox[8'ha7]=8'h5c;
        sbox[8'ha8]=8'hc2; sbox[8'ha9]=8'hd3; sbox[8'haa]=8'hac; sbox[8'hab]=8'h62;
        sbox[8'hac]=8'h91; sbox[8'had]=8'h95; sbox[8'hae]=8'he4; sbox[8'haf]=8'h79;
        sbox[8'hb0]=8'he7; sbox[8'hb1]=8'hc8; sbox[8'hb2]=8'h37; sbox[8'hb3]=8'h6d;
        sbox[8'hb4]=8'h8d; sbox[8'hb5]=8'hd5; sbox[8'hb6]=8'h4e; sbox[8'hb7]=8'ha9;
        sbox[8'hb8]=8'h6c; sbox[8'hb9]=8'h56; sbox[8'hba]=8'hf4; sbox[8'hbb]=8'hea;
        sbox[8'hbc]=8'h65; sbox[8'hbd]=8'h7a; sbox[8'hbe]=8'hae; sbox[8'hbf]=8'h08;
        sbox[8'hc0]=8'hba; sbox[8'hc1]=8'h78; sbox[8'hc2]=8'h25; sbox[8'hc3]=8'h2e;
        sbox[8'hc4]=8'h1c; sbox[8'hc5]=8'ha6; sbox[8'hc6]=8'hb4; sbox[8'hc7]=8'hc6;
        sbox[8'hc8]=8'he8; sbox[8'hc9]=8'hdd; sbox[8'hca]=8'h74; sbox[8'hcb]=8'h1f;
        sbox[8'hcc]=8'h4b; sbox[8'hcd]=8'hbd; sbox[8'hce]=8'h8b; sbox[8'hcf]=8'h8a;
        sbox[8'hd0]=8'h70; sbox[8'hd1]=8'h3e; sbox[8'hd2]=8'hb5; sbox[8'hd3]=8'h66;
        sbox[8'hd4]=8'h48; sbox[8'hd5]=8'h03; sbox[8'hd6]=8'hf6; sbox[8'hd7]=8'h0e;
        sbox[8'hd8]=8'h61; sbox[8'hd9]=8'h35; sbox[8'hda]=8'h57; sbox[8'hdb]=8'hb9;
        sbox[8'hdc]=8'h86; sbox[8'hdd]=8'hc1; sbox[8'hde]=8'h1d; sbox[8'hdf]=8'h9e;
        sbox[8'he0]=8'he1; sbox[8'he1]=8'hf8; sbox[8'he2]=8'h98; sbox[8'he3]=8'h11;
        sbox[8'he4]=8'h69; sbox[8'he5]=8'hd9; sbox[8'he6]=8'h8e; sbox[8'he7]=8'h94;
        sbox[8'he8]=8'h9b; sbox[8'he9]=8'h1e; sbox[8'hea]=8'h87; sbox[8'heb]=8'he9;
        sbox[8'hec]=8'hce; sbox[8'hed]=8'h55; sbox[8'hee]=8'h28; sbox[8'hef]=8'hdf;
        sbox[8'hf0]=8'h8c; sbox[8'hf1]=8'ha1; sbox[8'hf2]=8'h89; sbox[8'hf3]=8'h0d;
        sbox[8'hf4]=8'hbf; sbox[8'hf5]=8'he6; sbox[8'hf6]=8'h42; sbox[8'hf7]=8'h68;
        sbox[8'hf8]=8'h41; sbox[8'hf9]=8'h99; sbox[8'hfa]=8'h2d; sbox[8'hfb]=8'h0f;
        sbox[8'hfc]=8'hb0; sbox[8'hfd]=8'h54; sbox[8'hfe]=8'hbb; sbox[8'hff]=8'h16;
    end

    // Inverse S-box for decryption
    logic [7:0] inv_sbox [0:255];
    initial begin
        inv_sbox[8'h00]=8'h52; inv_sbox[8'h01]=8'h09; inv_sbox[8'h02]=8'h6a; inv_sbox[8'h03]=8'hd5;
        inv_sbox[8'h04]=8'h30; inv_sbox[8'h05]=8'h36; inv_sbox[8'h06]=8'ha5; inv_sbox[8'h07]=8'h38;
        inv_sbox[8'h08]=8'hbf; inv_sbox[8'h09]=8'h40; inv_sbox[8'h0a]=8'ha3; inv_sbox[8'h0b]=8'h9e;
        inv_sbox[8'h0c]=8'h81; inv_sbox[8'h0d]=8'hf3; inv_sbox[8'h0e]=8'hd7; inv_sbox[8'h0f]=8'hfb;
        inv_sbox[8'h10]=8'h7c; inv_sbox[8'h11]=8'he3; inv_sbox[8'h12]=8'h39; inv_sbox[8'h13]=8'h82;
        inv_sbox[8'h14]=8'h9b; inv_sbox[8'h15]=8'h2f; inv_sbox[8'h16]=8'hff; inv_sbox[8'h17]=8'h87;
        inv_sbox[8'h18]=8'h34; inv_sbox[8'h19]=8'h8e; inv_sbox[8'h1a]=8'h43; inv_sbox[8'h1b]=8'h44;
        inv_sbox[8'h1c]=8'hc4; inv_sbox[8'h1d]=8'hde; inv_sbox[8'h1e]=8'he9; inv_sbox[8'h1f]=8'hcb;
        inv_sbox[8'h20]=8'h54; inv_sbox[8'h21]=8'h7b; inv_sbox[8'h22]=8'h94; inv_sbox[8'h23]=8'h32;
        inv_sbox[8'h24]=8'ha6; inv_sbox[8'h25]=8'hc2; inv_sbox[8'h26]=8'h23; inv_sbox[8'h27]=8'h3d;
        inv_sbox[8'h28]=8'hee; inv_sbox[8'h29]=8'h4c; inv_sbox[8'h2a]=8'h95; inv_sbox[8'h2b]=8'h0b;
        inv_sbox[8'h2c]=8'h42; inv_sbox[8'h2d]=8'hfa; inv_sbox[8'h2e]=8'hc3; inv_sbox[8'h2f]=8'h4e;
        inv_sbox[8'h30]=8'h08; inv_sbox[8'h31]=8'h2e; inv_sbox[8'h32]=8'ha1; inv_sbox[8'h33]=8'h66;
        inv_sbox[8'h34]=8'h28; inv_sbox[8'h35]=8'hd9; inv_sbox[8'h36]=8'h24; inv_sbox[8'h37]=8'hb2;
        inv_sbox[8'h38]=8'h76; inv_sbox[8'h39]=8'h5b; inv_sbox[8'h3a]=8'ha2; inv_sbox[8'h3b]=8'h49;
        inv_sbox[8'h3c]=8'h6d; inv_sbox[8'h3d]=8'h8b; inv_sbox[8'h3e]=8'hd1; inv_sbox[8'h3f]=8'h25;
        inv_sbox[8'h40]=8'h72; inv_sbox[8'h41]=8'hf8; inv_sbox[8'h42]=8'hf6; inv_sbox[8'h43]=8'h64;
        inv_sbox[8'h44]=8'h86; inv_sbox[8'h45]=8'h68; inv_sbox[8'h46]=8'h98; inv_sbox[8'h47]=8'h16;
        inv_sbox[8'h48]=8'hd4; inv_sbox[8'h49]=8'ha4; inv_sbox[8'h4a]=8'h5c; inv_sbox[8'h4b]=8'hcc;
        inv_sbox[8'h4c]=8'h5d; inv_sbox[8'h4d]=8'h65; inv_sbox[8'h4e]=8'hb6; inv_sbox[8'h4f]=8'h92;
        inv_sbox[8'h50]=8'h6c; inv_sbox[8'h51]=8'h70; inv_sbox[8'h52]=8'h48; inv_sbox[8'h53]=8'h50;
        inv_sbox[8'h54]=8'hfd; inv_sbox[8'h55]=8'hed; inv_sbox[8'h56]=8'hb9; inv_sbox[8'h57]=8'hda;
        inv_sbox[8'h58]=8'h5e; inv_sbox[8'h59]=8'h15; inv_sbox[8'h5a]=8'h46; inv_sbox[8'h5b]=8'h57;
        inv_sbox[8'h5c]=8'ha7; inv_sbox[8'h5d]=8'h8d; inv_sbox[8'h5e]=8'h9d; inv_sbox[8'h5f]=8'h84;
        inv_sbox[8'h60]=8'h90; inv_sbox[8'h61]=8'hd8; inv_sbox[8'h62]=8'hab; inv_sbox[8'h63]=8'h00;
        inv_sbox[8'h64]=8'h8c; inv_sbox[8'h65]=8'hbc; inv_sbox[8'h66]=8'hd3; inv_sbox[8'h67]=8'h0a;
        inv_sbox[8'h68]=8'hf7; inv_sbox[8'h69]=8'he4; inv_sbox[8'h6a]=8'h58; inv_sbox[8'h6b]=8'h05;
        inv_sbox[8'h6c]=8'hb8; inv_sbox[8'h6d]=8'hb3; inv_sbox[8'h6e]=8'h45; inv_sbox[8'h6f]=8'h06;
        inv_sbox[8'h70]=8'hd0; inv_sbox[8'h71]=8'h2c; inv_sbox[8'h72]=8'h1e; inv_sbox[8'h73]=8'h8f;
        inv_sbox[8'h74]=8'hca; inv_sbox[8'h75]=8'h3f; inv_sbox[8'h76]=8'h0f; inv_sbox[8'h77]=8'h02;
        inv_sbox[8'h78]=8'hc1; inv_sbox[8'h79]=8'haf; inv_sbox[8'h7a]=8'hbd; inv_sbox[8'h7b]=8'h03;
        inv_sbox[8'h7c]=8'h01; inv_sbox[8'h7d]=8'h13; inv_sbox[8'h7e]=8'h8a; inv_sbox[8'h7f]=8'h6b;
        inv_sbox[8'h80]=8'h3a; inv_sbox[8'h81]=8'h91; inv_sbox[8'h82]=8'h11; inv_sbox[8'h83]=8'h41;
        inv_sbox[8'h84]=8'h4f; inv_sbox[8'h85]=8'h67; inv_sbox[8'h86]=8'hdc; inv_sbox[8'h87]=8'hea;
        inv_sbox[8'h88]=8'h97; inv_sbox[8'h89]=8'hf2; inv_sbox[8'h8a]=8'hcf; inv_sbox[8'h8b]=8'hce;
        inv_sbox[8'h8c]=8'hf0; inv_sbox[8'h8d]=8'hb4; inv_sbox[8'h8e]=8'he6; inv_sbox[8'h8f]=8'h73;
        inv_sbox[8'h90]=8'h96; inv_sbox[8'h91]=8'hac; inv_sbox[8'h92]=8'h74; inv_sbox[8'h93]=8'h22;
        inv_sbox[8'h94]=8'he7; inv_sbox[8'h95]=8'had; inv_sbox[8'h96]=8'h35; inv_sbox[8'h97]=8'h85;
        inv_sbox[8'h98]=8'he2; inv_sbox[8'h99]=8'hf9; inv_sbox[8'h9a]=8'h37; inv_sbox[8'h9b]=8'he8;
        inv_sbox[8'h9c]=8'h1c; inv_sbox[8'h9d]=8'h75; inv_sbox[8'h9e]=8'hdf; inv_sbox[8'h9f]=8'h6e;
        inv_sbox[8'ha0]=8'h47; inv_sbox[8'ha1]=8'hf1; inv_sbox[8'ha2]=8'h1a; inv_sbox[8'ha3]=8'h71;
        inv_sbox[8'ha4]=8'h1d; inv_sbox[8'ha5]=8'h29; inv_sbox[8'ha6]=8'hc5; inv_sbox[8'ha7]=8'h89;
        inv_sbox[8'ha8]=8'h6f; inv_sbox[8'ha9]=8'hb7; inv_sbox[8'haa]=8'h62; inv_sbox[8'hab]=8'h0e;
        inv_sbox[8'hac]=8'haa; inv_sbox[8'had]=8'h18; inv_sbox[8'hae]=8'hbe; inv_sbox[8'haf]=8'h1b;
        inv_sbox[8'hb0]=8'hfc; inv_sbox[8'hb1]=8'h56; inv_sbox[8'hb2]=8'h3e; inv_sbox[8'hb3]=8'h4b;
        inv_sbox[8'hb4]=8'hc6; inv_sbox[8'hb5]=8'hd2; inv_sbox[8'hb6]=8'h79; inv_sbox[8'hb7]=8'h20;
        inv_sbox[8'hb8]=8'h9a; inv_sbox[8'hb9]=8'hdb; inv_sbox[8'hba]=8'hc0; inv_sbox[8'hbb]=8'hfe;
        inv_sbox[8'hbc]=8'h78; inv_sbox[8'hbd]=8'hcd; inv_sbox[8'hbe]=8'h5a; inv_sbox[8'hbf]=8'hf4;
        inv_sbox[8'hc0]=8'h1f; inv_sbox[8'hc1]=8'hdd; inv_sbox[8'hc2]=8'ha8; inv_sbox[8'hc3]=8'h33;
        inv_sbox[8'hc4]=8'h88; inv_sbox[8'hc5]=8'h07; inv_sbox[8'hc6]=8'hc7; inv_sbox[8'hc7]=8'h31;
        inv_sbox[8'hc8]=8'hb1; inv_sbox[8'hc9]=8'h12; inv_sbox[8'hca]=8'h10; inv_sbox[8'hcb]=8'h59;
        inv_sbox[8'hcc]=8'h27; inv_sbox[8'hcd]=8'h80; inv_sbox[8'hce]=8'hec; inv_sbox[8'hcf]=8'h5f;
        inv_sbox[8'hd0]=8'h60; inv_sbox[8'hd1]=8'h51; inv_sbox[8'hd2]=8'h7f; inv_sbox[8'hd3]=8'ha9;
        inv_sbox[8'hd4]=8'h19; inv_sbox[8'hd5]=8'hb5; inv_sbox[8'hd6]=8'h4a; inv_sbox[8'hd7]=8'h0d;
        inv_sbox[8'hd8]=8'h2d; inv_sbox[8'hd9]=8'he5; inv_sbox[8'hda]=8'h7a; inv_sbox[8'hdb]=8'h9f;
        inv_sbox[8'hdc]=8'h93; inv_sbox[8'hdd]=8'hc9; inv_sbox[8'hde]=8'h9c; inv_sbox[8'hdf]=8'hef;
        inv_sbox[8'he0]=8'ha0; inv_sbox[8'he1]=8'he0; inv_sbox[8'he2]=8'h3b; inv_sbox[8'he3]=8'h4d;
        inv_sbox[8'he4]=8'hae; inv_sbox[8'he5]=8'h2a; inv_sbox[8'he6]=8'hf5; inv_sbox[8'he7]=8'hb0;
        inv_sbox[8'he8]=8'hc8; inv_sbox[8'he9]=8'heb; inv_sbox[8'hea]=8'hbb; inv_sbox[8'heb]=8'h3c;
        inv_sbox[8'hec]=8'h83; inv_sbox[8'hed]=8'h53; inv_sbox[8'hee]=8'h99; inv_sbox[8'hef]=8'h61;
        inv_sbox[8'hf0]=8'h17; inv_sbox[8'hf1]=8'h2b; inv_sbox[8'hf2]=8'h04; inv_sbox[8'hf3]=8'h7e;
        inv_sbox[8'hf4]=8'hba; inv_sbox[8'hf5]=8'h77; inv_sbox[8'hf6]=8'hd6; inv_sbox[8'hf7]=8'h26;
        inv_sbox[8'hf8]=8'he1; inv_sbox[8'hf9]=8'h69; inv_sbox[8'hfa]=8'h14; inv_sbox[8'hfb]=8'h63;
        inv_sbox[8'hfc]=8'h55; inv_sbox[8'hfd]=8'h21; inv_sbox[8'hfe]=8'h0c; inv_sbox[8'hff]=8'h7d;
    end

    // =========================================================================
    // Round Constants (Rcon) for Key Expansion
    // =========================================================================
    logic [7:0] rcon [0:14];
    initial begin
        rcon[0]  = 8'h01; rcon[1]  = 8'h02; rcon[2]  = 8'h04; rcon[3]  = 8'h08;
        rcon[4]  = 8'h10; rcon[5]  = 8'h20; rcon[6]  = 8'h40; rcon[7]  = 8'h80;
        rcon[8]  = 8'h1b; rcon[9]  = 8'h36; rcon[10] = 8'h6c; rcon[11] = 8'hd8;
        rcon[12] = 8'hab; rcon[13] = 8'h4d; rcon[14] = 8'h9a;
    end

    // =========================================================================
    // Internal State
    // =========================================================================
    typedef enum logic [3:0] {
        IDLE,
        KEY_EXPAND,
        INIT_CTR,
        PROC_AAD,
        WAIT_DATA,      // Wait for data after AAD processing
        ENCRYPT_DATA,
        DECRYPT_DATA,
        FINAL_BLOCK,
        CALC_TAG,
        VERIFY_TAG,
        DONE_STATE
    } state_t;

    state_t state, next_state;

    // Key schedule storage (15 round keys for AES-256: initial + 14 rounds)
    logic [127:0] round_keys [0:14];
    logic [3:0]   key_round;
    logic         key_expanded;

    // Counter for CTR mode
    logic [127:0] counter;
    logic [127:0] counter_block [0:3];  // 4 parallel counters

    // GHASH state for authentication
    logic [127:0] ghash_state;
    logic [127:0] hash_subkey;  // H = AES_K(0^128)

    // Data lengths for final tag calculation
    logic [63:0]  aad_len;
    logic [63:0]  cipher_len;

    // Round processing
    logic [3:0]   round_cnt;

    // Latched control signals (captured at start)
    logic         mode_encrypt;    // Latched encrypt/decrypt mode
    logic [127:0] aes_state [0:3];  // 4 parallel AES states
    logic [127:0] aes_out [0:3];

    // Pipeline registers
    logic [DATA_WIDTH-1:0] data_reg;
    logic                  is_last_block;

    // =========================================================================
    // AES Core Functions
    // =========================================================================

    // SubBytes - Apply S-box to each byte
    function automatic [127:0] sub_bytes(input [127:0] state_in);
        logic [127:0] result;
        for (int i = 0; i < 16; i++) begin
            result[i*8 +: 8] = sbox[state_in[i*8 +: 8]];
        end
        return result;
    endfunction

    // Inverse SubBytes
    function automatic [127:0] inv_sub_bytes(input [127:0] state_in);
        logic [127:0] result;
        for (int i = 0; i < 16; i++) begin
            result[i*8 +: 8] = inv_sbox[state_in[i*8 +: 8]];
        end
        return result;
    endfunction

    // ShiftRows - Cyclically shift rows
    function automatic [127:0] shift_rows(input [127:0] state_in);
        logic [7:0] s [0:15];
        logic [7:0] r [0:15];
        // Unpack state (column-major order)
        for (int i = 0; i < 16; i++) s[i] = state_in[i*8 +: 8];
        // Row 0: no shift
        r[0] = s[0]; r[4] = s[4]; r[8]  = s[8];  r[12] = s[12];
        // Row 1: shift left by 1
        r[1] = s[5]; r[5] = s[9]; r[9]  = s[13]; r[13] = s[1];
        // Row 2: shift left by 2
        r[2] = s[10]; r[6] = s[14]; r[10] = s[2]; r[14] = s[6];
        // Row 3: shift left by 3
        r[3] = s[15]; r[7] = s[3]; r[11] = s[7]; r[15] = s[11];
        // Pack result
        return {r[15], r[14], r[13], r[12], r[11], r[10], r[9], r[8],
                r[7], r[6], r[5], r[4], r[3], r[2], r[1], r[0]};
    endfunction

    // Inverse ShiftRows
    function automatic [127:0] inv_shift_rows(input [127:0] state_in);
        logic [7:0] s [0:15];
        logic [7:0] r [0:15];
        for (int i = 0; i < 16; i++) s[i] = state_in[i*8 +: 8];
        // Row 0: no shift
        r[0] = s[0]; r[4] = s[4]; r[8]  = s[8];  r[12] = s[12];
        // Row 1: shift right by 1
        r[1] = s[13]; r[5] = s[1]; r[9]  = s[5]; r[13] = s[9];
        // Row 2: shift right by 2
        r[2] = s[10]; r[6] = s[14]; r[10] = s[2]; r[14] = s[6];
        // Row 3: shift right by 3
        r[3] = s[7]; r[7] = s[11]; r[11] = s[15]; r[15] = s[3];
        return {r[15], r[14], r[13], r[12], r[11], r[10], r[9], r[8],
                r[7], r[6], r[5], r[4], r[3], r[2], r[1], r[0]};
    endfunction

    // xtime - Multiply by x (used in MixColumns)
    function automatic [7:0] xtime(input [7:0] b);
        return (b[7]) ? ((b << 1) ^ 8'h1b) : (b << 1);
    endfunction

    // MixColumns - Mix column transformation
    function automatic [127:0] mix_columns(input [127:0] state_in);
        logic [7:0] s [0:15];
        logic [7:0] r [0:15];
        for (int i = 0; i < 16; i++) s[i] = state_in[i*8 +: 8];
        for (int c = 0; c < 4; c++) begin
            logic [7:0] a0, a1, a2, a3;
            a0 = s[c*4+0]; a1 = s[c*4+1]; a2 = s[c*4+2]; a3 = s[c*4+3];
            r[c*4+0] = xtime(a0) ^ xtime(a1) ^ a1 ^ a2 ^ a3;
            r[c*4+1] = a0 ^ xtime(a1) ^ xtime(a2) ^ a2 ^ a3;
            r[c*4+2] = a0 ^ a1 ^ xtime(a2) ^ xtime(a3) ^ a3;
            r[c*4+3] = xtime(a0) ^ a0 ^ a1 ^ a2 ^ xtime(a3);
        end
        return {r[15], r[14], r[13], r[12], r[11], r[10], r[9], r[8],
                r[7], r[6], r[5], r[4], r[3], r[2], r[1], r[0]};
    endfunction

    // Inverse MixColumns
    function automatic [127:0] inv_mix_columns(input [127:0] state_in);
        logic [7:0] s [0:15];
        logic [7:0] r [0:15];
        for (int i = 0; i < 16; i++) s[i] = state_in[i*8 +: 8];
        for (int c = 0; c < 4; c++) begin
            logic [7:0] a0, a1, a2, a3;
            logic [7:0] x2_0, x2_1, x2_2, x2_3;
            logic [7:0] x4_0, x4_1, x4_2, x4_3;
            logic [7:0] x8_0, x8_1, x8_2, x8_3;
            a0 = s[c*4+0]; a1 = s[c*4+1]; a2 = s[c*4+2]; a3 = s[c*4+3];
            x2_0 = xtime(a0); x2_1 = xtime(a1); x2_2 = xtime(a2); x2_3 = xtime(a3);
            x4_0 = xtime(x2_0); x4_1 = xtime(x2_1); x4_2 = xtime(x2_2); x4_3 = xtime(x2_3);
            x8_0 = xtime(x4_0); x8_1 = xtime(x4_1); x8_2 = xtime(x4_2); x8_3 = xtime(x4_3);
            // 0e=8+4+2, 0b=8+2+1, 0d=8+4+1, 09=8+1
            r[c*4+0] = (x8_0^x4_0^x2_0) ^ (x8_1^x2_1^a1) ^ (x8_2^x4_2^a2) ^ (x8_3^a3);
            r[c*4+1] = (x8_0^a0) ^ (x8_1^x4_1^x2_1) ^ (x8_2^x2_2^a2) ^ (x8_3^x4_3^a3);
            r[c*4+2] = (x8_0^x4_0^a0) ^ (x8_1^a1) ^ (x8_2^x4_2^x2_2) ^ (x8_3^x2_3^a3);
            r[c*4+3] = (x8_0^x2_0^a0) ^ (x8_1^x4_1^a1) ^ (x8_2^a2) ^ (x8_3^x4_3^x2_3);
        end
        return {r[15], r[14], r[13], r[12], r[11], r[10], r[9], r[8],
                r[7], r[6], r[5], r[4], r[3], r[2], r[1], r[0]};
    endfunction

    // =========================================================================
    // GF(2^128) Multiplication for GHASH
    // =========================================================================
    // Bit-serial implementation - correct and simple
    // GCM uses reflected bit order and polynomial R = 0xE1000000...

    function automatic [127:0] gf128_mult(input [127:0] X, input [127:0] Y);
        logic [127:0] Z;  // Result accumulator
        logic [127:0] V;  // Shifting register
        logic [127:0] R;  // Reduction polynomial (reflected)

        Z = 128'h0;
        V = X;
        R = 128'hE1000000_00000000_00000000_00000000;  // x^127 + x^126 + x^121 + 1

        for (int i = 127; i >= 0; i--) begin
            // If Y[i] is set, XOR V into result
            if (Y[i]) Z = Z ^ V;

            // Multiply V by x (shift right, reduce if needed)
            if (V[0])
                V = (V >> 1) ^ R;
            else
                V = V >> 1;
        end

        return Z;
    endfunction

    // =========================================================================
    // Key Expansion Logic
    // =========================================================================
    logic [31:0] temp_word;
    logic [255:0] key_reg;

    // Key expansion for AES-256 (generates 15 round keys)
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            key_expanded <= 1'b0;
            key_round <= 4'd0;
            key_reg <= '0;
            for (int i = 0; i < 15; i++) round_keys[i] <= '0;
        end else if (key_valid) begin
            // Load initial key
            key_reg <= key;
            round_keys[0] <= key[255:128];
            round_keys[1] <= key[127:0];
            key_round <= 4'd2;
            key_expanded <= 1'b0;
        end else if (!key_expanded && key_round < 4'd15) begin
            // Expand key schedule
            logic [31:0] w0, w1, w2, w3, w4, w5, w6, w7;
            logic [31:0] new_w0, new_w1, new_w2, new_w3;

            // Get last 8 words
            w0 = round_keys[key_round-2][127:96];
            w1 = round_keys[key_round-2][95:64];
            w2 = round_keys[key_round-2][63:32];
            w3 = round_keys[key_round-2][31:0];
            w4 = round_keys[key_round-1][127:96];
            w5 = round_keys[key_round-1][95:64];
            w6 = round_keys[key_round-1][63:32];
            w7 = round_keys[key_round-1][31:0];

            // RotWord + SubWord + Rcon for w0
            temp_word = {sbox[w7[23:16]], sbox[w7[15:8]], sbox[w7[7:0]], sbox[w7[31:24]]};
            new_w0 = w0 ^ temp_word ^ {rcon[key_round/2 - 1], 24'h0};
            new_w1 = w1 ^ new_w0;
            new_w2 = w2 ^ new_w1;
            new_w3 = w3 ^ new_w2;

            round_keys[key_round] <= {new_w0, new_w1, new_w2, new_w3};

            if (key_round < 4'd14) begin
                // SubWord only for middle expansion
                logic [31:0] sub_w3;
                sub_w3 = {sbox[new_w3[31:24]], sbox[new_w3[23:16]],
                          sbox[new_w3[15:8]], sbox[new_w3[7:0]]};
                round_keys[key_round+1] <= {w4 ^ sub_w3,
                                            w5 ^ w4 ^ sub_w3,
                                            w6 ^ w5 ^ w4 ^ sub_w3,
                                            w7 ^ w6 ^ w5 ^ w4 ^ sub_w3};
                key_round <= key_round + 4'd2;
            end else begin
                key_round <= key_round + 4'd1;
                key_expanded <= 1'b1;
            end
        end
    end

    // =========================================================================
    // AES Encryption Round (for CTR mode - always encrypt)
    // =========================================================================
    function automatic [127:0] aes_round(input [127:0] state_in, input [127:0] rkey, input logic is_last);
        logic [127:0] after_sub, after_shift, after_mix;
        after_sub = sub_bytes(state_in);
        after_shift = shift_rows(after_sub);
        if (is_last)
            return after_shift ^ rkey;  // Last round: no MixColumns
        else begin
            after_mix = mix_columns(after_shift);
            return after_mix ^ rkey;
        end
    endfunction

    // =========================================================================
    // Main State Machine
    // =========================================================================
    always_ff @(posedge clk or negedge rst_n) begin
        if (!rst_n) begin
            state <= IDLE;
            ready <= 1'b1;
            done <= 1'b0;
            auth_fail <= 1'b0;
            data_out <= '0;
            data_out_valid <= 1'b0;
            tag_out <= '0;
            tag_valid <= 1'b0;
            counter <= '0;
            ghash_state <= '0;
            hash_subkey <= '0;
            aad_len <= '0;
            cipher_len <= '0;
            round_cnt <= '0;
            is_last_block <= 1'b0;
            mode_encrypt <= 1'b1;
            for (int i = 0; i < 4; i++) begin
                aes_state[i] <= '0;
                aes_out[i] <= '0;
                counter_block[i] <= '0;
            end
        end else begin
            // Default outputs
            data_out_valid <= 1'b0;
            tag_valid <= 1'b0;
            done <= 1'b0;

            case (state)
                IDLE: begin
                    ready <= key_expanded;
                    auth_fail <= 1'b0;
                    if (start && key_expanded) begin
                        ready <= 1'b0;
                        // Latch operation mode
                        mode_encrypt <= encrypt;
                        // Initialize counter: IV || 0^31 || 1
                        counter <= {iv, 32'h00000001};
                        ghash_state <= '0;
                        aad_len <= '0;
                        cipher_len <= '0;
                        round_cnt <= '0;

                        // First, compute H = AES_K(0^128)
                        aes_state[0] <= round_keys[0];  // AddRoundKey with zero block
                        state <= KEY_EXPAND;  // Repurpose for H computation
                    end
                end

                KEY_EXPAND: begin
                    // Compute H = AES_K(0^128) for GHASH
                    if (round_cnt < 4'd14) begin
                        aes_state[0] <= aes_round(aes_state[0], round_keys[round_cnt+1], (round_cnt == 4'd13));
                        round_cnt <= round_cnt + 1;
                    end else begin
                        hash_subkey <= aes_state[0];
                        round_cnt <= '0;
                        state <= INIT_CTR;
                    end
                end

                INIT_CTR: begin
                    // Encrypt initial counter for final tag XOR
                    // J0 = IV || 0^31 || 1
                    aes_state[0] <= counter ^ round_keys[0];
                    // Transition based on available inputs
                    if (aad_valid) begin
                        state <= PROC_AAD;
                    end else if (data_valid) begin
                        state <= mode_encrypt ? ENCRYPT_DATA : DECRYPT_DATA;
                    end else begin
                        // Wait for data to arrive
                        state <= WAIT_DATA;
                        ready <= 1'b1;  // Signal we're ready to receive data
                    end
                end

                PROC_AAD: begin
                    // Process Additional Authenticated Data
                    if (aad_valid) begin
                        ghash_state <= gf128_mult(ghash_state ^ aad, hash_subkey);
                        aad_len <= aad_len + 64'd128;
                        if (aad_last) begin
                            // AAD done, now wait for data or finish
                            if (data_valid) begin
                                state <= mode_encrypt ? ENCRYPT_DATA : DECRYPT_DATA;
                            end else begin
                                state <= WAIT_DATA;
                            end
                        end
                    end
                end

                WAIT_DATA: begin
                    // Wait for data to arrive after AAD processing
                    ready <= 1'b1;
                    if (data_valid) begin
                        ready <= 1'b0;
                        // Capture data and start processing immediately
                        data_reg <= data_in;
                        is_last_block <= data_last;
                        // Set up counters for all 4 parallel blocks
                        for (int i = 0; i < 4; i++) begin
                            counter_block[i] <= counter + i + 1;
                            aes_state[i] <= (counter + i + 1) ^ round_keys[0];
                        end
                        counter <= counter + 4;
                        round_cnt <= 4'd1;  // Start at round 1 (round 0 is init)
                        state <= mode_encrypt ? ENCRYPT_DATA : DECRYPT_DATA;
                        // For decrypt, update GHASH with ciphertext now
                        if (!mode_encrypt) begin
                            ghash_state <= gf128_mult(
                                gf128_mult(
                                    gf128_mult(
                                        gf128_mult(ghash_state ^ data_in[127:0], hash_subkey)
                                        ^ data_in[255:128], hash_subkey)
                                    ^ data_in[383:256], hash_subkey)
                                ^ data_in[511:384], hash_subkey);
                            cipher_len <= cipher_len + 64'd512;
                        end
                    end
                end

                ENCRYPT_DATA: begin
                    if (data_valid || round_cnt > 0) begin
                        if (round_cnt == 0) begin
                            // Load data and prepare counters
                            data_reg <= data_in;
                            is_last_block <= data_last;
                            // Set up 4 parallel counter blocks
                            for (int i = 0; i < 4; i++) begin
                                counter_block[i] <= counter + i + 1;
                                aes_state[i] <= (counter + i + 1) ^ round_keys[0];
                            end
                            counter <= counter + 4;
                            round_cnt <= 4'd1;
                        end else if (round_cnt < 4'd14) begin
                            // AES rounds on counter blocks
                            for (int i = 0; i < 4; i++) begin
                                aes_state[i] <= aes_round(aes_state[i], round_keys[round_cnt], 1'b0);
                            end
                            round_cnt <= round_cnt + 1;
                        end else if (round_cnt == 4'd14) begin
                            // Final round
                            for (int i = 0; i < 4; i++) begin
                                aes_out[i] <= aes_round(aes_state[i], round_keys[14], 1'b1);
                            end
                            round_cnt <= round_cnt + 1;
                        end else begin
                            // XOR with plaintext to get ciphertext
                            logic [511:0] keystream;
                            logic [511:0] ciphertext;
                            keystream = {aes_out[3], aes_out[2], aes_out[1], aes_out[0]};
                            ciphertext = data_reg ^ keystream;
                            data_out <= ciphertext;
                            data_out_valid <= 1'b1;
                            cipher_len <= cipher_len + 64'd512;

                            // Update GHASH with ciphertext blocks
                            ghash_state <= gf128_mult(
                                gf128_mult(
                                    gf128_mult(
                                        gf128_mult(ghash_state ^ ciphertext[127:0], hash_subkey)
                                        ^ ciphertext[255:128], hash_subkey)
                                    ^ ciphertext[383:256], hash_subkey)
                                ^ ciphertext[511:384], hash_subkey);

                            round_cnt <= '0;
                            if (is_last_block) begin
                                state <= FINAL_BLOCK;
                            end
                        end
                    end
                end

                DECRYPT_DATA: begin
                    if (data_valid || round_cnt > 0) begin
                        if (round_cnt == 0) begin
                            data_reg <= data_in;
                            is_last_block <= data_last;
                            for (int i = 0; i < 4; i++) begin
                                counter_block[i] <= counter + i + 1;
                                aes_state[i] <= (counter + i + 1) ^ round_keys[0];
                            end
                            counter <= counter + 4;
                            round_cnt <= 4'd1;

                            // Update GHASH with ciphertext (before decryption)
                            ghash_state <= gf128_mult(
                                gf128_mult(
                                    gf128_mult(
                                        gf128_mult(ghash_state ^ data_in[127:0], hash_subkey)
                                        ^ data_in[255:128], hash_subkey)
                                    ^ data_in[383:256], hash_subkey)
                                ^ data_in[511:384], hash_subkey);
                            cipher_len <= cipher_len + 64'd512;
                        end else if (round_cnt < 4'd14) begin
                            for (int i = 0; i < 4; i++) begin
                                aes_state[i] <= aes_round(aes_state[i], round_keys[round_cnt], 1'b0);
                            end
                            round_cnt <= round_cnt + 1;
                        end else if (round_cnt == 4'd14) begin
                            for (int i = 0; i < 4; i++) begin
                                aes_out[i] <= aes_round(aes_state[i], round_keys[14], 1'b1);
                            end
                            round_cnt <= round_cnt + 1;
                        end else begin
                            logic [511:0] keystream;
                            logic [511:0] plaintext;
                            keystream = {aes_out[3], aes_out[2], aes_out[1], aes_out[0]};
                            plaintext = data_reg ^ keystream;
                            data_out <= plaintext;
                            data_out_valid <= 1'b1;

                            round_cnt <= '0;
                            if (is_last_block) begin
                                state <= FINAL_BLOCK;
                            end
                        end
                    end
                end

                FINAL_BLOCK: begin
                    // Process length block: AAD_len || Cipher_len (both in bits)
                    logic [127:0] len_block;
                    len_block = {aad_len, cipher_len};
                    ghash_state <= gf128_mult(ghash_state ^ len_block, hash_subkey);

                    // Start encrypting J0 for final tag
                    aes_state[0] <= {iv, 32'h00000001} ^ round_keys[0];
                    round_cnt <= 4'd1;
                    state <= CALC_TAG;
                end

                CALC_TAG: begin
                    if (round_cnt < 4'd14) begin
                        aes_state[0] <= aes_round(aes_state[0], round_keys[round_cnt], 1'b0);
                        round_cnt <= round_cnt + 1;
                    end else if (round_cnt == 4'd14) begin
                        aes_out[0] <= aes_round(aes_state[0], round_keys[14], 1'b1);
                        round_cnt <= round_cnt + 1;
                    end else begin
                        // Tag = GHASH ^ AES_K(J0)
                        tag_out <= ghash_state ^ aes_out[0];
                        tag_valid <= 1'b1;

                        if (mode_encrypt) begin
                            state <= DONE_STATE;
                        end else begin
                            state <= VERIFY_TAG;
                        end
                    end
                end

                VERIFY_TAG: begin
                    // Constant-time comparison
                    auth_fail <= (tag_out != tag_in);
                    state <= DONE_STATE;
                end

                DONE_STATE: begin
                    done <= 1'b1;
                    ready <= 1'b1;
                    state <= IDLE;
                end

                default: state <= IDLE;
            endcase
        end
    end

endmodule
