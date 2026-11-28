THE LOCKER HEIST

Course: CL1004 Object Oriented Programming
Semester: Fall 2026
Section: BSE 3A
Group: 5
Lab Instructor: Mozeb Ahmed Khan

Team Members:
Uswah Fatima 25F-3073
Maheen Waheed 25F-3040

Files:
heist.h: All structs, enums, exceptions, template and classes
heist.cpp: Code of all functions
main.cpp: Main function and menus
clue.txt, locations.txt, characters.txt, rules.txt, about.txt: Data files for the game
scoreBoard.txt: Made by the game when the first game ends

How To Run:
Open the project in Visual Studio
Keep all txt files in the same folder as main.cpp
Press Ctrl Shift B to build
Press Ctrl F5 to run

Changes From Manual:
MenuChoice uses ExitGame because Exit is already in GameState
Leader board class is named ScoreBoard because LeaderBoard is already in MenuChoice
TileRack has a tilePositions array because Tile struct has no position
Tile racks are in GameEngine for composition
Cook, Guard and Servant use one HouseHelp class
characters.txt has 8 lines because the victim is also in it
Old DMA code is kept in comments as the manual says
Wrong accusation and interview with low credibility give minus 5
Quitting the game counts as LOSE

Limitations:
Clear screen only works on Windows
Word can be seen on the board so forming the word is easy
After both words the culprit is shown so accusing is easy
Text files must be in the exact format
Only single player
