PROJECT: Junior Design Challenge
AUTHORS: Charlotte Lokere, Wilson Wu, Alisa Yurevich, Shannon Crandley

This branch contains the final version of our code for each of the eight demos:
    1. Solo Demo 1 Light
    2. Solo Demo 1 Dark
    3. Solo Demo 2 Light
    4. Solo Demo 2 Dark
    5. Partner Demo 1 Light
    6. Partner Demo 1 Dark
    7. Partner Demo 2 Light
    8. Partner Demo 2 Dark
There are 4 seperate .cpp files which contain the code needed to execute each of
these patterns. Note that the dark version of each demo uses the same code, but
the WALL_DIS parameters needs to be adjusted.

At the top of each demo file there are a list of paramaters. These mostly indicate
the time (in milliseconds) various different motions need to be performed, such 
as turning. For clarity, partner_demo2 parameters end with _2, solo_demo parameters
end with _S, and solo_demo2 paramters end with _S2. Throughout the codebase, 
parameters which do not change during runtime are written fully capitalized. These
are used to tweak values based on how the hardware is performing. 

The loop in main.cpp controlled calibration and which demo will be performed. When
code is flashed or the RESET button on the Arduino is pressed, the loop will wait
for the calibration button to be pressed. An LED will then flash red, and the user
should put the color sensor over red, yellow, blue, and black, in that order. The
LED will flash when it is safe to move the bot to the next color, and 3 seconds 
later calibration will start for that color.

After calibration, the demo will begin. In main.cpp, the function call corresponding
to the desired demo should be uncommented. This is documented more throughly in 
main.cpp. 
