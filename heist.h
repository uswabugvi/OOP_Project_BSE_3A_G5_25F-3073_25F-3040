#ifndef HEIST_H
#define HEIST_H

// needed so visual studio allow localtime
#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

// forward declare for friend class
class GameEngine;

// enum for word rows
enum WordRow
{
    Word1,
    Word2
};

// enum for game state
enum GameState
{
    Menu,
    Playing,
    Won,
    Lost,
    Exit
};

// enum for main menu
// exitgame name because exit already in gamestate
enum MenuChoice
{
    NewGame = 1,
    LeaderBoard,
    About,
    Rules,
    ExitGame
};

// tile struct one letter slot
// struct used for reuse of data
struct Tile
{
    char tileLetter;
    bool filled;

    // friend functions for tile
    friend ostream& operator<<(ostream& out, const Tile& tile);
    friend istream& operator>>(istream& in, Tile& tile);
    friend bool operator==(const Tile& first, const Tile& second);
    friend bool operator==(const Tile& tile, char letter);
};

// clue struct carry letter and position to board
struct Clue
{
    char clueLetter;
    int cluePosition;
    WordRow clueRow;
};

// location struct data of one place
struct Location
{
    string locName;
    char letterClueLoc;
    int boardPosLoc;
    WordRow locRow;
    bool locSearchFlag;

    // friend functions for location
    friend ostream& operator<<(ostream& out, const Location& place);
    friend istream& operator>>(istream& in, Location& place);
};

// helper functions
string readLine();
bool isNumber(string text);
int readChoice(int minimum, int maximum);
bool readYesNo();
string toUpperText(string text);
string replaceCharacter(string text, char oldLetter, char newLetter);
int splitLine(string line, string parts[], int maxParts);

// base exception class
class GameException
{
protected:
    string message;

public:
    GameException();
    GameException(string text);
    virtual ~GameException();
    virtual string getMessage() const;
};

// file missing or corrupt
class FileException : public GameException
{
public:
    FileException(string text);
};

// wrong input
class InvalidInputException : public GameException
{
public:
    InvalidInputException(string text);
};

// wrong position
class InvalidPositionException : public GameException
{
public:
    InvalidPositionException(string text);
};

// slot already filled
class SlotFilledException : public GameException
{
public:
    SlotFilledException(string text);
};

// row already complete
class WordCompleteException : public GameException
{
public:
    WordCompleteException(string text);
};

// row not complete yet
class WordIncompleteException : public GameException
{
public:
    WordIncompleteException(string text);
};

// wrong word
class InvalidWordException : public GameException
{
public:
    InvalidWordException(string text);
};

// rack full
class RackFullException : public GameException
{
public:
    RackFullException(string text);
};

// rack empty
class RackEmptyException : public GameException
{
public:
    RackEmptyException(string text);
};

// credibility low
class LowCredibilityException : public GameException
{
public:
    LowCredibilityException(string text);
};

// wrong accuse
class WrongAccusationException : public GameException
{
public:
    WrongAccusationException(string text);
};

// template dynamic array
// template code in header file
template <class T>
class DynamicArray
{
private:
    T* data;
    int size;

public:
    DynamicArray();
    DynamicArray(int arraySize);
    DynamicArray(const DynamicArray<T>& other);
    DynamicArray<T>& operator=(const DynamicArray<T>& other);
    ~DynamicArray();

    // make new array
    void resize(int newSize);

    int getSize() const;

    // index operator
    T& operator[](int index);
    const T& operator[](int index) const;
};

// default constructor
template <class T>
DynamicArray<T>::DynamicArray()
{
    data = NULL;
    size = 0;
}

// constructor with size
template <class T>
DynamicArray<T>::DynamicArray(int arraySize)
{
    data = NULL;
    size = 0;
    resize(arraySize);
}

// deep copy constructor
template <class T>
DynamicArray<T>::DynamicArray(const DynamicArray<T>& other)
{
    data = NULL;
    size = 0;
    resize(other.size);
    for (int i = 0; i < size; i++)
    {
        data[i] = other.data[i];
    }
}

// deep copy assignment
template <class T>
DynamicArray<T>& DynamicArray<T>::operator=(const DynamicArray<T>& other)
{
    // self assign check
    if (this == &other)
    {
        return *this;
    }
    resize(other.size);
    for (int i = 0; i < size; i++)
    {
        data[i] = other.data[i];
    }
    return *this;
}

// destructor
template <class T>
DynamicArray<T>::~DynamicArray()
{
    delete[] data;
    data = NULL;
    size = 0;
}

// delete old and make new
template <class T>
void DynamicArray<T>::resize(int newSize)
{
    delete[] data;
    data = NULL;
    size = 0;
    if (newSize > 0)
    {
        data = new T[newSize];
        size = newSize;
    }
}

// get size
template <class T>
int DynamicArray<T>::getSize() const
{
    return size;
}

// index operator
template <class T>
T& DynamicArray<T>::operator[](int index)
{
    if (index < 0 || index >= size)
    {
        throw InvalidPositionException("array index is out of range");
    }
    return data[index];
}

// index operator const
template <class T>
const T& DynamicArray<T>::operator[](int index) const
{
    if (index < 0 || index >= size)
    {
        throw InvalidPositionException("array index is out of range");
    }
    return data[index];
}

// abstract base class character
class Character
{
    // game engine is friend class
    friend class GameEngine;

protected:
    string characterName;
    string characterRole;
    string nationality;
    bool isCulprit;
    bool interviewed;

public:
    Character();
    Character(string name, string role, string nation);
    virtual ~Character();

    // getters
    string getName() const;
    string getRole() const;
    string getNationality() const;
    bool getIsCulprit() const;
    bool isInterviewed() const;

    // setters
    void setName(string name);
    void setRole(string role);
    void setNationality(string nation);
    void setIsCulprit(bool value);
    void setInterviewed(bool value);

    // pure virtual so class is abstract
    virtual void display() const = 0;

    // credibility needed for interview
    virtual int getRequiredCredibility() const;

    // check credibility for interview
    bool canBeInterviewed(int credibility) const;

    // check suspect or not
    virtual bool isSuspect() const;

    // clue for word 2
    virtual Clue getClue() const;
    virtual void setClue(char letter, int position);

    // friend functions for character
    friend ostream& operator<<(ostream& out, const Character& person);
    friend istream& operator>>(istream& in, Character& person);
};

// victim is owner not suspect
class Victim : public Character
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Victim();
    Victim(string name, string role, string nation, char letter, int position);
    ~Victim();

    void display() const;
    int getRequiredCredibility() const;
    Clue getClue() const;
    void setClue(char letter, int position);
};

// detective is player
// turns increase by game engine
class Detective : public Character
{
private:
    int credibility;
    int turns;

public:
    Detective();
    Detective(string name, int startCredibility);
    ~Detective();

    int getCredibility() const;
    int getTurns() const;
    void setCredibility(int value);
    void setTurns(int value);

    // minus credibility
    void reduceCredibility(int amount);

    void display() const;
};

// suspect class parent of 7 suspects
class Suspect : public Character
{
protected:
    string suspectGroup;

public:
    Suspect();
    Suspect(string name, string role, string nation, string group);
    virtual ~Suspect();

    string getSuspectGroup() const;
    bool isSuspect() const;
    void display() const;
};

// virtual inheritance for diamond problem
class BusinessRelations : virtual public Suspect
{
public:
    BusinessRelations();
    BusinessRelations(string name, string role, string nation);
    virtual ~BusinessRelations();

    void display() const;
};

// virtual inheritance for diamond problem
class CloseRelations : virtual public Suspect
{
public:
    CloseRelations();
    CloseRelations(string name, string role, string nation);
    virtual ~CloseRelations();

    void display() const;
};

// house help for cook guard servant
class HouseHelp : public Suspect
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    HouseHelp();
    HouseHelp(string name, string role, string nation, char letter, int position);
    ~HouseHelp();

    void display() const;
    int getRequiredCredibility() const;
    Clue getClue() const;
    void setClue(char letter, int position);
};

// partner class
class Partner : public BusinessRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    Partner();
    Partner(string name, string role, string nation, char letter, int position);
    ~Partner();

    void display() const;
    int getRequiredCredibility() const;
    Clue getClue() const;
    void setClue(char letter, int position);
};

// owner child class
class OwnerChild : public CloseRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    OwnerChild();
    OwnerChild(string name, string role, string nation, char letter, int position);
    ~OwnerChild();

    void display() const;
    int getRequiredCredibility() const;
    Clue getClue() const;
    void setClue(char letter, int position);
};

// pa from both classes
// diamond problem solved by virtual
class PA : public BusinessRelations, public CloseRelations
{
private:
    WordRow clueRowChar;
    char letterClueChar;
    int boardPosChar;

public:
    PA();
    PA(string name, string role, string nation, char letter, int position);
    ~PA();

    void display() const;
    int getRequiredCredibility() const;
    Clue getClue() const;
    void setClue(char letter, int position);
};

// cottage class
// aggregation with location
class Cottage
{
private:
    // old dma code
    // Location* locations;
    DynamicArray<Location> locations;
    int locationCount;

public:
    static const int TOTAL_LOCATIONS = 7;

    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    // read locations file
    void loadLocations(string fileName, int profileColumn);

    void setLocation(int index, string name, char letter, int position);
    int getLocationCount() const;
    bool isSearched(int index) const;
    string getLocationName(int index) const;

    // search location
    Clue searchLocation(int index);

    // get clue again
    Clue getLocationClue(int index) const;

    void displayLocations() const;
};

// scrabble jagged board 7 and 8 slots
// position is index
class Scrabble
{
private:
    // old dma code
    // Tile** board;
    DynamicArray<Tile>* board;
    string word1;
    string word2;

public:
    static const int TOTAL_ROWS = 2;
    static const int WORD1_SIZE = 7;
    static const int WORD2_SIZE = 8;

    Scrabble();
    Scrabble(const Scrabble& other);
    Scrabble& operator=(const Scrabble& other);
    ~Scrabble();

    void setWords(string first, string second);
    string getWord(WordRow row) const;
    int getRowSize(WordRow row) const;

    bool isValidPosition(WordRow row, int position) const;
    bool isSlotFilled(WordRow row, int position) const;

    // place letter on board
    void placeLetter(Clue clue);

    bool isRowComplete(WordRow row) const;
    string getRowLetters(WordRow row) const;

    // check word
    bool checkWord(WordRow row, string guess) const;

    void displayBoard() const;
    void clearBoard();

    // friend functions for board
    friend ostream& operator<<(ostream& out, const Scrabble& game);
    friend istream& operator>>(istream& in, Scrabble& game);
};

// tile rack class
class TileRack
{
private:
    // old dma code
    // Tile* tiles;
    // int* tilePositions;
    DynamicArray<Tile> tiles;
    DynamicArray<int> tilePositions;
    int capacity;
    int count;

public:
    TileRack();
    TileRack(int rackCapacity);
    TileRack(const TileRack& other);
    TileRack& operator=(const TileRack& other);
    ~TileRack();

    bool isFull() const;
    bool isEmpty() const;
    int getCount() const;
    int getCapacity() const;

    // add letter
    void addTile(char letter, int position);

    // remove letter
    bool removeLetter(char letter);

    void clearRack();

    // get letters
    string getLetters() const;

    // letters by position
    string getLettersByPosition() const;

    void displayRack() const;

    // plus operator to merge racks
    friend TileRack operator+(const TileRack& first, const TileRack& second);
};

// score board class
class ScoreBoard
{
private:
    string fileName;

public:
    ScoreBoard();
    ScoreBoard(string name);

    void addScore(string detectiveName, string result, int credibility, int turnsLeft, string culprit);
    void displayScores() const;
};

// game engine class runs game
// composition with detective cottage scrabble tile rack
// association with score board
class GameEngine
{
private:
    // singleton object
    static GameEngine* instance;

    Detective detective;
    Cottage cottage;
    Scrabble scrabble;
    TileRack locationRack;
    TileRack characterRack;
    ScoreBoard* scoreBoard;

    Character** people;
    int peopleCount;

    int culpritProfile;
    string culpritRole;
    string culpritName;

    int maxTurns;
    int startCredibility;
    int wrongTurnPenalty;
    int wrongWordPenalty;

    bool word1Solved;
    bool word2Solved;

    GameState state;

    // private for singleton
    GameEngine();
    GameEngine(const GameEngine& other);
    GameEngine& operator=(const GameEngine& other);

    Character* createCharacter(string name, string role, string nation, char letter, int position);
    void freePeople();
    void nextTurn();
    void displayPeople() const;
    void revealCulprit() const;

public:
    static const int TOTAL_PEOPLE = 8;
    static const int TOTAL_PROFILES = 7;

    // singleton functions
    static GameEngine* getInstance();
    static void destroyInstance();

    ~GameEngine();

    void setScoreBoard(ScoreBoard* board);

    void showTitle() const;
    void showAbout() const;
    void showRules() const;
    void showMainMenu() const;
    void showGameMenu() const;
    void showScoreBoard() const;

    // read rules file
    void loadRules();

    // read clue file and pick culprit
    void loadClues();

    // read characters file
    void loadCharacters();

    // check name
    bool isValidName(string name) const;
    string askDetectiveName();

    void startNewGame(string detectiveName);
    void showStatus() const;

    // game menu functions
    void visitLocation();
    void interviewPerson();
    void viewBoard() const;
    void formWord();
    void accuseSuspect();
    void quitGame();

    // check lose
    void checkGameOver();

    // show result and save
    void endGame();

    GameState getState() const;
    void setState(GameState newState);
};

#endif
