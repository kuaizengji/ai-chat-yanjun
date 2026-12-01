// RV16EP CPU for COMP1003 26F.
// One instruction per clock. PC is the instruction index.
// JALR rd, rs1, imm: rd <- PC + 1; PC <- rs1 + zero_extend(imm[5:0]).
module pj_cpu (
  input [15:0] Instruction,
  input [15:0] Dout,
  input c,
  input clr,
  input dir,
  input en,
  input [15:0] Z16,
  input [2:0] Z3,
  output [15:0] APC,
  output [15:0] Din,
  output [15:0] ASL,
  output str,
  output ld,
  output [15:0] PC,
  output [15:0] R0,
  output [15:0] R1,
  output [15:0] R2,
  output [15:0] R3,
  output [15:0] R4,
  output [15:0] R5,
  output [15:0] R6,
  output [15:0] R7
);
  reg [15:0] pc;
  reg [15:0] rf [0:7];

  wire [3:0] op  = Instruction[3:0];
  wire [2:0] f_rd = Instruction[6:4];
  wire [2:0] f_rs1 = Instruction[9:7];
  wire [2:0] f_rs2 = Instruction[12:10];
  wire [2:0] f_fun = Instruction[15:13];
  wire [5:0] imm_i = Instruction[15:10];
  wire [5:0] imm_s = {Instruction[15:13], Instruction[6:4]};
  wire [7:0] imm_u = Instruction[14:7];
  wire [11:0] imm_j = Instruction[15:4];

  wire [15:0] ra_val = rf[f_rs1];
  wire [15:0] rb_val = rf[f_rs2];
  wire [15:0] imm_i_z = {10'b0, imm_i};
  wire [15:0] imm_s_z = {10'b0, imm_s};
  wire [15:0] imm_u_z = {8'b0, imm_u};
  wire [15:0] imm_j_z = {4'b0, imm_j};
  wire [15:0] broff_z = {10'b0, imm_s};

  wire is_alu0 = (op == 4'h0);
  wire is_alu1 = (op == 4'h1);
  wire is_addi = (op == 4'h2);
  wire is_subi = (op == 4'h3);
  wire is_lw   = (op == 4'h4);
  wire is_beq  = (op == 4'h5);
  wire is_bne  = (op == 4'h6);
  wire is_blss = (op == 4'h7);
  wire is_blsu = (op == 4'h8);
  wire is_lui  = (op == 4'h9);
  wire is_sw   = (op == 4'hA);
  wire is_jmp  = (op == 4'hB);
  wire is_jalr = (op == 4'hC);

  wire alu0_we = is_alu0 && (f_fun == 3'b001 || f_fun == 3'b010 || f_fun == 3'b011);
  wire [15:0] sum_ab = ra_val + rb_val;
  wire [15:0] diff_ab = ra_val - rb_val;
  wire [15:0] prod_ab = ra_val * rb_val;
  wire [15:0] alu0_y =
      (f_fun == 3'b001) ? sum_ab :
      (f_fun == 3'b010) ? prod_ab :
      (f_fun == 3'b011) ? diff_ab : 16'b0;

  wire [15:0] sll_y = ra_val << rb_val[3:0];
  wire [15:0] srl_y = ra_val >> rb_val[3:0];
  wire sg = $signed(ra_val) > $signed(rb_val);
  wire se = ra_val == rb_val;
  wire sl = $signed(ra_val) < $signed(rb_val);
  wire ug = ra_val > rb_val;
  wire ul = ra_val < rb_val;
  wire [15:0] scp_y = {13'b0, sl, se, sg};
  wire [15:0] ucp_y = {13'b0, ul, se, ug};
  wire [15:0] alu1_y =
      (f_fun == 3'b000) ? scp_y :
      (f_fun == 3'b001) ? srl_y :
      (f_fun == 3'b010) ? sll_y :
      (f_fun == 3'b011) ? ucp_y : 16'b0;

  wire [15:0] addi_y = ra_val + imm_i_z;
  wire [15:0] subi_y = ra_val - imm_i_z;
  wire [15:0] link_y = pc + 16'd1;
  wire [15:0] wdata =
      is_lw   ? Dout :
      alu0_we ? alu0_y :
      is_alu1 ? alu1_y :
      is_addi ? addi_y :
      is_subi ? subi_y :
      is_lui  ? imm_u_z :
      is_jalr ? link_y : Z16;

  wire we = alu0_we | is_alu1 | is_addi | is_subi | is_lw | is_jalr | is_lui;

  wire taken =
      (is_beq  && (ra_val == rb_val)) ||
      (is_bne  && (ra_val != rb_val)) ||
      (is_blss && ($signed(ra_val) < $signed(rb_val))) ||
      (is_blsu && (ra_val < rb_val));
  wire [15:0] branch_y = pc + broff_z;
  wire [15:0] jalr_y = ra_val + imm_i_z;
  wire load_pc = taken | is_jmp | is_jalr;
  wire [15:0] pc_in = taken ? branch_y : is_jmp ? imm_j_z : jalr_y;
  wire [15:0] pc_step = dir ? (pc - 16'd1) : (pc + 16'd1);
  wire [15:0] pc_next = load_pc ? pc_in : (clr ? 16'b0 : pc_step);

  assign str = is_sw;
  assign ld = is_lw;
  assign Din = rb_val;
  assign ASL = ra_val + (is_sw ? imm_s_z : imm_i_z);
  assign PC = pc;
  assign APC = pc;
  assign R0 = rf[0];
  assign R1 = rf[1];
  assign R2 = rf[2];
  assign R3 = rf[3];
  assign R4 = rf[4];
  assign R5 = rf[5];
  assign R6 = rf[6];
  assign R7 = rf[7];

  integer i;
  initial begin
    pc = 16'b0;
    for (i = 0; i < 8; i = i + 1)
      rf[i] = 16'b0;
  end

  always @(posedge c) begin
    if (en) begin
      pc <= pc_next;
      if (we)
        rf[f_rd] <= wdata;
    end
  end
endmodule
