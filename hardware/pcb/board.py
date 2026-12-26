"""Equipment finder board for this reader's own copy of the indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
# The XIAO lies with its USB socket toward the cable slot (to the left). The cable's plug lies above the board
# at x -16 to 10, y 62 to 74, so only flat parts may go there. The button in the lid reaches down beside the board.
b = Board("equipment_finder", "Equipment finder board",
          outline=[(-32, 54.7), (-14.7, 54.7), (-14.7, 41.7, .5), (32, 41.7), (32, 76.7), (13.5, 76.7), (13.5, 88.4), (-31.8, 88.4), (-31.8, 76.7, .1), (-32, 76.7, .1)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-12.9, 43.9, 2.2), (-22.0, 62.5, 2.2)],
          texts=[("+", -16.6, 86.6, {"size": 1.2}), ("PHONE CHARGER'S PLUG", -4, 68, {"size": 1.0})],
          notes=["Pins as in equipment_finder.ino: D6 buzzer (LOW = on), D0 button to GND (pull-up inside the XIAO). D7 is free.",
                 "The phone charger plugs into the XIAO's own USB socket. R6 drains the charger after a power cut."])
b.core(xiao=(21.2, 67.4), wio=(-0.4, 51.0), rot=90, d0="BUTTON", d6="BUZZER", d7=None)
b.battery(plug=(-28.8, 58.4), fet=(17.0, 55.6), res=(21.6, 55.6))
b.radio_caps(c10u=(17.6, 44.0), c100n=(22.4, 44.0))
B = "Drains the phone charger after a power cut"
b.res("R6", "1k", {1: "+5V", 2: "GND"}, (27.0, 55.6), 0, "1206", block=B)
B = "Buzzer"
b.pnp_switch(2, "BUZZER", "BUZZ+", q=(-27.4, 79.4), rb=(-27.4, 83.2), rp=(-27.4, 86.4), block=B)
b.add("BZ1", "Device:Buzzer", "Buzzer_Beeper:Buzzer_12x9.5RM7.6", "3V active", {1: "BUZZ+", 2: "GND"}, (-13.8, 81.9), 0, "Active 3 V, 12 x 9.5 mm, pins 7.6 mm", "Active buzzer 3 V, 12 mm, at most 30 mA", B)
b.add("D1", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "BUZZ+", 2: "GND"}, (-20.6, 82.0), 90, "1N4148W", "Diode, SOD-123, takes the buzzer coil's kick", B)
b.jst("J2", "XH", 2, "BUTTON", {1: "BUTTON", 2: "GND"}, (6.0, 82.0), 0, {1: "B", 2: "G"}, "Button in the lid")
run(b)
