// RV16EP data memory. ROM stays in the top circuit.
// RAM  0x8000-0xBFFF
// MMIO 0xC000-0xFFFF
// str stores Din at ASL. ld drives Dout from ASL. Dmmio is MMIO[AIO].
module pj_ram (
  input c,
  input [15:0] Din,
  input [15:0] ASL,
  input str,
  input ld,
  input [15:0] AIO,
  output [15:0] Dout,
  output [15:0] Dmmio
);
  reg [15:0] ram  [0:16383];
  reg [15:0] mmio [0:16383];

  wire ram_sel  = (ASL[15:14] == 2'b10);
  wire mmio_sel = (ASL[15:14] == 2'b11);
  wire [13:0] word = ASL[13:0];

  assign Dout = (ld && ram_sel)  ? ram[word]  :
                (ld && mmio_sel) ? mmio[word] : 16'b0;
  assign Dmmio = mmio[AIO[13:0]];

  integer i;
  initial begin
    for (i = 0; i < 16384; i = i + 1) begin
      ram[i] = 16'b0;
      mmio[i] = 16'b0;
    end
  end

  always @(posedge c) begin
    if (str && ram_sel)
      ram[word] <= Din;
    if (str && mmio_sel)
      mmio[word] <= Din;
  end
endmodule
