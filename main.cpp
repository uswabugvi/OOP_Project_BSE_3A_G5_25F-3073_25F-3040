#include "heist.h"

// main function
int main()
{
    // random seed
    srand((unsigned int)time(0));

    // score board object association
    ScoreBoard scoreBoard("scoreBoard.txt");

    // get game engine
    GameEngine* engine = GameEngine::getInstance();
    engine->setScoreBoard(&scoreBoard);

    // show title
    engine->showTitle();

    bool running = true;
    while (running == true)
    {
        engine->setState(Menu);
        engine->showMainMenu();
        try
        {
            int number = readChoice(NewGame, ExitGame);
            MenuChoice choice = (MenuChoice)number;

            if (choice == NewGame)
            {
                // ask name until valid
                string detectiveName = "";
                bool nameDone = false;
                while (nameDone == false)
                {
                    try
                    {
                        detectiveName = engine->askDetectiveName();
                        nameDone = true;
                    }
                    catch (InvalidInputException& error)
                    {
                        cout << error.getMessage() << endl;
                    }
                }

                engine->startNewGame(detectiveName);

                // show rules at start
                try
                {
                    engine->showRules();
                }
                catch (FileException& error)
                {
                    cout << error.getMessage() << endl;
                }

                // game loop
                while (engine->getState() == Playing)
                {
                    engine->showStatus();
                    engine->showGameMenu();
                    try
                    {
                        int gameChoice = readChoice(1, 6);
                        if (gameChoice == 1)
                        {
                            engine->visitLocation();
                        }
                        else if (gameChoice == 2)
                        {
                            engine->interviewPerson();
                        }
                        else if (gameChoice == 3)
                        {
                            engine->viewBoard();
                        }
                        else if (gameChoice == 4)
                        {
                            engine->formWord();
                        }
                        else if (gameChoice == 5)
                        {
                            engine->accuseSuspect();
                        }
                        else
                        {
                            engine->quitGame();
                        }
                    }
                    catch (InvalidInputException& error)
                    {
                        cout << error.getMessage() << endl;
                    }
                    catch (LowCredibilityException& error)
                    {
                        cout << error.getMessage() << endl;
                    }
                    catch (InvalidWordException& error)
                    {
                        cout << error.getMessage() << endl;
                    }
                    catch (WrongAccusationException& error)
                    {
                        cout << error.getMessage() << endl;
                    }
                    catch (GameException& error)
                    {
                        cout << error.getMessage() << endl;
                    }

                    // check lose after turn
                    engine->checkGameOver();
                }

                // show result
                if (engine->getState() == Won || engine->getState() == Lost)
                {
                    try
                    {
                        engine->endGame();
                    }
                    catch (GameException& error)
                    {
                        cout << error.getMessage() << endl;
                    }
                    cout << "Press Enter to go back to the Main Menu";
                    readLine();
                    // clear screen
                    system("cls");
                }
            }
            else if (choice == LeaderBoard)
            {
                engine->showScoreBoard();
            }
            else if (choice == About)
            {
                engine->showAbout();
            }
            else if (choice == Rules)
            {
                engine->showRules();
            }
            else
            {
                engine->setState(Exit);
                running = false;
                cout << "Thank you for playing The Locker Heist" << endl;
            }
        }
        catch (FileException& error)
        {
            cout << error.getMessage() << endl;
        }
        catch (GameException& error)
        {
            cout << error.getMessage() << endl;
        }
    }

    // delete game engine
    GameEngine::destroyInstance();
    return 0;
}
