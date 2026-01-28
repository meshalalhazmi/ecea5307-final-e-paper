clock_epaper_app
================

Clock application for the Waveshare 4.2" e-Paper (B/W, V2.x) using the
Waveshare Raspberry Pi C library.

Notes
- Uses /dev/spidev0.0 and libgpiod for GPIO control.
- Default pin wiring is the Waveshare Raspberry Pi wiring (BCM 17/25/8/24/18/10/11).
- Renders the current time once per minute using partial refresh.

Build
  make

Run
  clock_epaper_app         # update once per minute
  clock_epaper_app --once  # single update (for testing)
