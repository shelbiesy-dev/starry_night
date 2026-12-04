# Pseudocode — Hold the Night

START
  open the page

  // Question 1
  IF the painting did not load
      show Error 1: empty canvas, "The canvas is empty. Please reload."
      STOP

  show the start screen
  WAIT until the visitor clicks Connect
  IF no board is found
      show Error 2 (see Question 2)
  show the dark painting at 10% brightness
  LED off


EVERY 50 ms
  read pressure from the sensor (0 to 4095)

  // Question 2 (not pressing is NOT an error: the board still sends 0)
  IF Connect found no board (none connected, port list closed, or the allowed board is not plugged in)
     OR no data from the board for 3 seconds after connecting
      show Error 2: fog over the sky, "The night is hidden. Connect the star."
      keep the Connect button visible so the visitor can try again
      LED breathes every 2 seconds
      check again every 1 second
      WHEN the board is plugged back in: reconnect by itself
      WHEN valid data comes again: the fog slowly clears, continue from the dark painting (10%)
      SKIP the rest

  // Question 3
  IF pressure is 4000 or more for 30 seconds
      show Error 3: pencil sketch, "The painting is unfinished. Check the sensor."
      go back to normal when pressure is below 4000
      SKIP the rest

  // Question 4
  IF pressure is 500 or more
      PRESSING
  ELSE
      LET GO


PRESSING
  // Question 5
  IF the painting is less than 100% lit
      turn the lights on from the houses up to the stars
      brightness goes up 5% every second (20 seconds to full)
      LED gets brighter with the painting
  ELSE
      play "ding" (only the first time)
      the sky brushstrokes start to flow
      9 seconds after 100%: the navy night sky fades in over 3 seconds
      (the night sky is fully in at 12 seconds)

      // Question 6
      IF pressure is 2500 or more AND the night sky is fully in
          show 5 to 8 stars in random places in the sky
              sizes 20%, 50%, 80%, 100% (small stars most often: 4 : 3 : 2 : 1)
              each star fades in (0.22–0.40 s), shines (1.5–3 s), fades out (0.40–0.75 s)
          show a shooting star in 2 of 3 hard presses
          while pressing hard, also show a shooting star every 3 seconds
          LED blinks

      // Question 7
      IF held for 30 seconds after 100% lit
          sunrise: the moon turns into the sun (15 seconds)
          morning: play "ding", hold still (10 seconds)
          credits (10 seconds)
          fade out (2 seconds)
          go back to the dark painting (10%)


LET GO
  IF lighting up
      brightness goes down 10% every second until 10%
  IF in the night sky
      wait 10 seconds, then fade to black in 5 seconds
  IF in the sunrise or the morning
      fade toward dark

  // Question 8 (the 10 seconds start when the screen is fully dark)
  IF pressed again within 10 seconds after it is dark
      continue from where it stopped
  ELSE
      go back to the dark painting (10%)
      clear the stars, the night sky and the morning