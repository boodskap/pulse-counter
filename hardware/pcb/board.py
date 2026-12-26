"""Pulse and speed counter board for the shared indoor case. x and y are the case's own (as in case.part.txt)."""
from boardkit import Board, run
b = Board("pulse_counter", "Pulse and speed counter board", date="2026-12-26",
          outline=[(-32.4, 41.7), (-31.2, 41.7, .5), (-31.2, 44.2), (-25.2, 44.2), (-25.2, 41.7, .5), (32.4, 41.7), (32.4, 70.7), (-32.4, 70.7)],
          radius=0.6, holes=[(29.6, 43.9, 2.2), (-21.0, 43.9, 2.2), (-20.2, 59.6, 2.2)],
          notes=["Pins as in pulse_counter.ino: D6 pulse input (LOW = contact closed or sensor on). D0 and D7 are free.",
                 "CONTACT: a contact or an open collector without any voltage of its own. 5-30V: a sensor's output with its own supply, isolated by U4.",
                 "Use only one of the two. The isolation is for noise and separate supplies up to 30 V DC, not for mains."],
          isolated=["SENSOR+", "SENSOR-", "LED_A"], no_ground=[(-32.4, 56.6, -18.0, 63.0), (-32.4, 62.0, -13.2, 70.7)])
b.core(xiao=(4.5, 57.0), wio=(23.1, 57.0), rot=0, d0=None, d6="PULSE", d7=None)
b.battery(plug=(-29.2, 48.0), fet=(19.6, 64.2), res=(24.4, 64.2))
b.radio_caps(c10u=(19.6, 60.4), c100n=(24.4, 60.4))
B = "Contact without voltage"
b.jst("J2", "XH", 2, "CONTACT", {1: "PULSE_IN", 2: "GND"}, (-14.2, 57.0), 0, {1: "+", 2: "-"}, B)
# Right at the plug, before any resistor: takes static and the spikes that motors nearby put on the cable
b.add("U3", "Power_Protection:USBLC6-2SC6", "Package_TO_SOT_SMD:SOT-23-6", "USBLC6-2SC6", {1: "PULSE_IN", 2: "GND", 3: "PULSE_IN", 4: "PULSE_IN", 5: None, 6: "PULSE_IN"}, (-15.6, 48.4), 0, "USBLC6-2SC6", "Protection against static and surges for two wires, SOT-23-6", B)
b.res("R3", "1k", {1: "PULSE_IN", 2: "PULSE"}, (-10.4, 47.2), 0, block=B)
b.res("R2", "100k", {1: "+3V3", 2: "PULSE"}, (-6.6, 51.6), 90, block=B)
b.cap("C3", "10nF", {1: "PULSE", 2: "GND"}, (-6.6, 47.2), 90, block=B)
B = "Sensor with its own supply, 5 to 30 V DC, isolated"
b.jst("J3", "XH", 3, "5-30V", {1: "SENSOR+", 2: None, 3: "SENSOR-"}, (-29.4, 66.3), 0, {1: "+", 3: "-"}, B)
b.res("R4", "4.7k", {1: "SENSOR+", 2: "LED_A"}, (-20.0, 66.0), 90, size="1206", block=B)
b.add("D1", "Diode:1N4148W", "Diode_SMD:D_SOD-123", "1N4148W", {1: "LED_A", 2: "SENSOR-"}, (-27.2, 58.6), 180, "1N4148W", "Diode, SOD-123, protects the optocoupler when plus and minus are swapped", B)
b.add("U4", "Isolator:LTV-817", "Package_DIP:DIP-4_W7.62mm", "PC817", {1: "LED_A", 2: "SENSOR-", 3: "GND", 4: "PULSE_IN"}, (-17.0, 67.3), 0, "PC817C or LTV-817C", "Optocoupler, DIP-4", B)
run(b)
