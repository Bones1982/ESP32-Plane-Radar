# R4.13 desktop radar fit prototype

This revision replaces the small controller clips with wide PCB supports and a removable edge clamp. Four M2 screws close the rear frame against the case. Raised lands on the screen retainer let you fit thin compliant pads to the actual PCB stack. USB-C exits on the right as seen from the rear. Part 00 is selectable: choose one UA, DL, AA, WN, B6, AS or blank base.

Part 07 is one T-shaped clamp. It replaces both former clamps and uses all three existing screw points on the R4.7 pocket. Use the supplied orientation and localized supports beneath the raised USB crossbar and its relief. Check the slicer preview and keep supports out of the bores.

## Reinforced pocket

Only part 03 changed from R4.11. The BOOT plunger has a 3.5 × 2.7 mm oval tip shifted inward based on the reported edge contact. Verify the actual tip does not bridge onto RESET or contact solder pins. With USB unplugged, verify that it lands near the center of BOOT, clicks and springs back before clamping the board or powering up. The USB-end screw posts are wider along the edge and have a 1.84 mm pilot with a beveled start. Reuse the existing T-clamp and M2 × 6 mm screws. Print the pocket flat with supports off and four walls. Start the screws straight by hand and tighten only until the board stops moving.

## Test the reinforced screw ears first

Print FIT-T-clamp-screw-ears flat in the supplied orientation. It reproduces the USB crossbar and both screw ears. Use 0.2 mm layers and four walls. Paint support beneath the raised crossbar and keep it out of the holes. Inspect the hole perimeters and the underside in the sliced preview. After removing support, both screws should slip through the holes by hand and sit flat. Try the coupon on the pocket, with the USB cable fully seated. Tighten gently by hand and check for splitting or layer separation. Use the same settings for part 07 if the coupon prints and holds cleanly.

The front of case 01 and FIT-Screen-seat has a shallow bevel around the screen opening. The seating lip and rear screen mount retain their fit. Print the screen-seat coupon first to check the visible surface and actual display fit. Keep the case front down. Inspect the first layers of the taper in preview. The other production parts are the same as R4.12.

## Print the fit parts first

Use PLA, a 0.4 mm nozzle, 0.2 mm layers, 100% scale and supports off. Keep the supplied orientations. Use four walls and 25% gyroid for the upper parts. If printing the base, use six walls, 65% gyroid and twelve top and bottom layers.

1. Print FIT-Screen-seat and 04. Insert the display with its tab down. Place thin nonconductive foam pads on the retainer lands where they overlap bare display PCB. Start around 0.5 mm and adjust to your board. Tighten the two screws lightly and evenly. Check for movement before closing the case. If it rattles, adjust pad thickness instead of tightening harder. Keep pads clear of the display flex and components.
2. Seat the C3 in pocket 03. Set clamp 07 over the board with its crossbar at USB-C and the long spine between the pin rows. Start all three M2 × 6 mm screws by hand. Check that the board sits flat, the female jumper housings seat on both rows, and the USB plug goes fully in. Tighten lightly. If any connection binds, remove the clamp and inspect the fit.
3. Try dock coupon B on your base. Use the matching case if it catches repeatably. Try A if B binds or C if B seats without catching. A and C case files are in Optional-case-fits. If none holds, the printed dock still needs a fit adjustment.

## Assemble after the checks

Use thirteen M2 × 6 mm screws: two for screen retainer 04, two for pocket 03 to rear frame 02, two for BOOT travel stop 05, three for T-clamp 07, and four for the rear cover. The socket-head screws previously shown have a 3.8 mm diameter, 1.93 mm head height and 6 mm under-head length.

Attach the travel stop (05) before installing the C3. The BOOT plunger is built into part 03, so skip the old part 06. With USB unplugged, lower the C3 without its clamps. The board must sit flat with the tab released. If the built-in tip preloads BOOT, remove the board and sand the tip very lightly, then recheck. Verify the tab clicks and releases BOOT before connecting USB. Install the C3 and T-clamp 07.

**MANDATORY CHECK - after all three T-clamp screws are tightened to their final snugness, and before closing or powering the unit:** press and release the external BOOT actuator several times. It must click normally, spring back and remain fully released at rest. **A button held down continuously OR a button that cannot be pressed is a failed assembly fit.** Loosen the clamp, check board seating, plunger/button alignment, interference and trapped wires, correct the fit, then retighten and repeat. Do not solve this by leaving the board loose. Stop assembly until this passes. Repeat the check after tightening the four rear-cover screws.

Keep your existing pin assignments. Guide the 10 cm leads into loose bends and keep them away from the new corner screw bosses and the BOOT actuator. Start all four rear screws before lightly tightening them. Verify the USB connector seats and the rear frame pulls flush.

The model uses the confirmed C3 outline of 22.5 × 18.0 mm, 23.8 mm overall including USB-C, and the 37.8 mm round display PCB. Assembly geometry was checked. Inspect the bridge support in your slicer before printing. Actual screen thickness, pressure at the display pads, screw grip in PLA, clamp retention and the path of your connected leads require physical fitting.

## Confirmed-fit screw listing

Brett confirmed this exact screw listing works with the printed R4.13 setup: [Sutemribor M2 x 6 mm socket-head cap screws, 0.4 mm pitch (Amazon B0CXQ7Q7L3)](https://www.amazon.com/dp/B0CXQ7Q7L3). The linked listing is a 105-piece pack; one complete radar needs **13 screws**. Select **M2 x 6 mm**, not a different variation. Start screws by hand and tighten lightly.
