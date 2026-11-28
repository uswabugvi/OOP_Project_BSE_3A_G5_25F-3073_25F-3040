#include "heist.h"

// helper functions

// read line
string readLine()
{
    string text;
    getline(cin, text);
    return text;
}

// check text is a number
bool isNumber(string text)
{
    int start = 0;
    if (text.length() == 0)
    {
        return false;
    }
    if (text[0] == '-')
    {
        start = 1;
    }
    if (start >= (int)text.length() || (int)text.length() > 5)
    {
        return false;
    }
    for (int i = start; i < (int)text.length(); i++)
    {
        if (text[i] < '0' || text[i] > '9')
        {
            return false;
        }
    }
    return true;
}

// read number for menu
int readChoice(int minimum, int maximum)
{
    string text = readLine();
    if (isNumber(text) == false)
    {
        throw InvalidInputException("please enter a number from the menu");
    }
    int number = atoi(text.c_str());
    if (number < minimum || number > maximum)
    {
        throw InvalidInputException("please enter a number from the menu");
    }
    return number;
}

// read y or n
bool readYesNo()
{
    string text = toUpperText(readLine());
    if (text == "Y")
    {
        return true;
    }
    if (text == "N")
    {
        return false;
    }
    throw InvalidInputException("please enter Y or N");
}

// make capital letters
string toUpperText(string text)
{
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] >= 'a' && text[i] <= 'z')
        {
            text[i] = (char)(text[i] - 32);
        }
    }
    return text;
}

// replace letter
string replaceCharacter(string text, char oldLetter, char newLetter)
{
    for (int i = 0; i < (int)text.length(); i++)
    {
        if (text[i] == oldLetter)
        {
            text[i] = newLetter;
        }
    }
    return text;
}

// split line by bar
int splitLine(string line, string parts[], int maxParts)
{
    int count = 0;
    string current = "";
    for (int i = 0; i < (int)line.length(); i++)
    {
        if (line[i] == '|')
        {
            if (count < maxParts)
            {
                parts[count] = current;
            }
            count++;
            current = "";
        }
        else
        {
            current = current + line[i];
        }
    }
    if (count < maxParts)
    {
        parts[count] = current;
    }
    count++;
    return count;
}

// struct functions

// print tile
ostream& operator<<(ostream& out, const Tile& tile)
{
    if (tile.filled == true)
    {
        out << "[" << tile.tileLetter << "]";
    }
    else
    {
        out << "[ ]";
    }
    return out;
}

// read tile
istream& operator>>(istream& in, Tile& tile)
{
    in >> tile.tileLetter;
    tile.filled = true;
    return in;
}

// compare two tiles
bool operator==(const Tile& first, const Tile& second)
{
    if (first.tileLetter == second.tileLetter)
    {
        return true;
    }
    return false;
}

// compare tile with letter
bool operator==(const Tile& tile, char letter)
{
    if (tile.tileLetter == letter)
    {
        return true;
    }
    return false;
}

// print location
ostream& operator<<(ostream& out, const Location& place)
{
    out << place.locName;
    return out;
}

// read location
istream& operator>>(istream& in, Location& place)
{
    in >> place.locName;
    return in;
}

// exceptions

// default message
GameException::GameException()
{
    message = "something went wrong";
}

// message constructor
GameException::GameException(string text)
{
    message = text;
}

// destructor
GameException::~GameException()
{
}

// get message
string GameException::getMessage() const
{
    return message;
}

// file error
FileException::FileException(string text) : GameException("File Error: " + text)
{
}

// input error
InvalidInputException::InvalidInputException(string text) : GameException("Invalid Input: " + text)
{
}

// position error
InvalidPositionException::InvalidPositionException(string text) : GameException("Invalid Position: " + text)
{
}

// filled error
SlotFilledException::SlotFilledException(string text) : GameException("Slot Filled: " + text)
{
}

// complete error
WordCompleteException::WordCompleteException(string text) : GameException("Word Complete: " + text)
{
}

// incomplete error
WordIncompleteException::WordIncompleteException(string text) : GameException("Word Incomplete: " + text)
{
}

// word error
InvalidWordException::InvalidWordException(string text) : GameException("Wrong Word: " + text)
{
}

// rack full error
RackFullException::RackFullException(string text) : GameException("Rack Full: " + text)
{
}

// rack empty error
RackEmptyException::RackEmptyException(string text) : GameException("Rack Empty: " + text)
{
}

// credibility error
LowCredibilityException::LowCredibilityException(string text) : GameException("Low Credibility: " + text)
{
}

// accuse error
WrongAccusationException::WrongAccusationException(string text) : GameException("Wrong Accusation: " + text)
{
}

// character class

// default constructor
Character::Character()
{
    characterName = "Unknown";
    characterRole = "Unknown";
    nationality = "Unknown";
    isCulprit = false;
    interviewed = false;
}

// constructor
Character::Character(string name, string role, string nation)
{
    characterName = name;
    characterRole = role;
    nationality = nation;
    isCulprit = false;
    interviewed = false;
}

// virtual destructor
Character::~Character()
{
}

string Character::getName() const
{
    return characterName;
}

string Character::getRole() const
{
    return characterRole;
}

string Character::getNationality() const
{
    return nationality;
}

bool Character::getIsCulprit() const
{
    return isCulprit;
}

bool Character::isInterviewed() const
{
    return interviewed;
}

void Character::setName(string name)
{
    characterName = name;
}

void Character::setRole(string role)
{
    characterRole = role;
}

void Character::setNationality(string nation)
{
    nationality = nation;
}

void Character::setIsCulprit(bool value)
{
    isCulprit = value;
}

void Character::setInterviewed(bool value)
{
    interviewed = value;
}

// default no limit
int Character::getRequiredCredibility() const
{
    return 0;
}

// check credibility for interview
bool Character::canBeInterviewed(int credibility) const
{
    if (credibility >= getRequiredCredibility())
    {
        return true;
    }
    return false;
}

// default not suspect
bool Character::isSuspect() const
{
    return false;
}

// default no clue
Clue Character::getClue() const
{
    Clue empty;
    empty.clueLetter = ' ';
    empty.cluePosition = 0;
    empty.clueRow = Word2;
    return empty;
}

// by default there is no clue to set
void Character::setClue(char letter, int position)
{
    // nothing to set
}

// print character
ostream& operator<<(ostream& out, const Character& person)
{
    out << person.characterName << " the " << person.characterRole << " Nationality " << person.nationality;
    return out;
}

// read character
istream& operator>>(istream& in, Character& person)
{
    in >> person.characterName;
    in >> person.characterRole;
    in >> person.nationality;
    return in;
}

// victim class

Victim::Victim() : Character()
{
    clueRowChar = Word2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

Victim::Victim(string name, string role, string nation, char letter, int position) : Character(name, role, nation)
{
    clueRowChar = Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

Victim::~Victim()
{
}

// show victim
void Victim::display() const
{
    cout << *this << endl;
    cout << "Owner of the cottage and victim of the theft so not a suspect" << endl;
}

// victim need 80
int Victim::getRequiredCredibility() const
{
    return 80;
}

// get clue
Clue Victim::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}

void Victim::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

// detective class

Detective::Detective() : Character("Detective", "Detective", "Malay")
{
    credibility = 100;
    turns = 0;
}

Detective::Detective(string name, int startCredibility) : Character(name, "Detective", "Malay")
{
    credibility = startCredibility;
    turns = 0;
}

Detective::~Detective()
{
}

int Detective::getCredibility() const
{
    return credibility;
}

int Detective::getTurns() const
{
    return turns;
}

void Detective::setCredibility(int value)
{
    credibility = value;
}

void Detective::setTurns(int value)
{
    turns = value;
}

// minus credibility not below 0
void Detective::reduceCredibility(int amount)
{
    credibility = credibility - amount;
    if (credibility < 0)
    {
        credibility = 0;
    }
}

// show detective
void Detective::display() const
{
    cout << "Detective " << characterName << endl;
    cout << "Credibility " << credibility << endl;
    cout << "Turns used " << turns << endl;
}

// suspect class

Suspect::Suspect() : Character()
{
    suspectGroup = "Suspect";
}

Suspect::Suspect(string name, string role, string nation, string group) : Character(name, role, nation)
{
    suspectGroup = group;
}

Suspect::~Suspect()
{
}

string Suspect::getSuspectGroup() const
{
    return suspectGroup;
}

// suspect can be accused
bool Suspect::isSuspect() const
{
    return true;
}

// show suspect
void Suspect::display() const
{
    cout << *this << endl;
    cout << "Group " << suspectGroup << endl;
}

// business relations class

BusinessRelations::BusinessRelations() : Suspect()
{
}

BusinessRelations::BusinessRelations(string name, string role, string nation) : Suspect(name, role, nation, "Business Relation")
{
}

BusinessRelations::~BusinessRelations()
{
}

// show business relation
void BusinessRelations::display() const
{
    cout << *this << endl;
    cout << "Group Business Relation of the owner" << endl;
}

// close relations class

CloseRelations::CloseRelations() : Suspect()
{
}

CloseRelations::CloseRelations(string name, string role, string nation) : Suspect(name, role, nation, "Close Relation")
{
}

CloseRelations::~CloseRelations()
{
}

// show close relation
void CloseRelations::display() const
{
    cout << *this << endl;
    cout << "Group Close Relation of the owner" << endl;
}

// house help class

HouseHelp::HouseHelp() : Suspect()
{
    clueRowChar = Word2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

HouseHelp::HouseHelp(string name, string role, string nation, char letter, int position) : Suspect(name, role, nation, "House Help")
{
    clueRowChar = Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

HouseHelp::~HouseHelp()
{
}

// show house help
void HouseHelp::display() const
{
    cout << *this << endl;
    cout << "Group House Help and can be interviewed at any time" << endl;
}

// no limit
int HouseHelp::getRequiredCredibility() const
{
    return 0;
}

Clue HouseHelp::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}

void HouseHelp::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

// partner class
// suspect constructor called because virtual base

Partner::Partner() : Suspect(), BusinessRelations()
{
    clueRowChar = Word2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

Partner::Partner(string name, string role, string nation, char letter, int position) : Suspect(name, role, nation, "Business Relation"), BusinessRelations(name, role, nation)
{
    clueRowChar = Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

Partner::~Partner()
{
}

// show partner
void Partner::display() const
{
    cout << *this << endl;
    cout << "Group Business Partner of the owner" << endl;
}

// partner need 50
int Partner::getRequiredCredibility() const
{
    return 50;
}

Clue Partner::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}

void Partner::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

// owner child class
// suspect constructor called because virtual base

OwnerChild::OwnerChild() : Suspect(), CloseRelations()
{
    clueRowChar = Word2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

OwnerChild::OwnerChild(string name, string role, string nation, char letter, int position) : Suspect(name, role, nation, "Close Relation"), CloseRelations(name, role, nation)
{
    clueRowChar = Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

OwnerChild::~OwnerChild()
{
}

// show child
void OwnerChild::display() const
{
    cout << *this << endl;
    cout << "Group Close Relation and is the teenage child of the owner" << endl;
}

// child need 75
int OwnerChild::getRequiredCredibility() const
{
    return 75;
}

Clue OwnerChild::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}

void OwnerChild::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

// pa class
// suspect constructor called once

PA::PA() : Suspect(), BusinessRelations(), CloseRelations()
{
    clueRowChar = Word2;
    letterClueChar = ' ';
    boardPosChar = 0;
}

PA::PA(string name, string role, string nation, char letter, int position) : Suspect(name, role, nation, "Business and Close Relation"), BusinessRelations(name, role, nation), CloseRelations(name, role, nation)
{
    clueRowChar = Word2;
    letterClueChar = letter;
    boardPosChar = position;
}

PA::~PA()
{
}

// show pa
void PA::display() const
{
    cout << *this << endl;
    cout << "Group Business and Close Relation and right hand of the owner" << endl;
}

// pa need 35
int PA::getRequiredCredibility() const
{
    return 35;
}

Clue PA::getClue() const
{
    Clue clue;
    clue.clueLetter = letterClueChar;
    clue.cluePosition = boardPosChar;
    clue.clueRow = clueRowChar;
    return clue;
}

void PA::setClue(char letter, int position)
{
    letterClueChar = letter;
    boardPosChar = position;
}

// cottage class

// make 7 locations
Cottage::Cottage()
{
    // old dma code
    // locations = new Location[TOTAL_LOCATIONS];
    locations.resize(TOTAL_LOCATIONS);
    locationCount = TOTAL_LOCATIONS;
    for (int i = 0; i < locationCount; i++)
    {
        locations[i].locName = "";
        locations[i].letterClueLoc = ' ';
        locations[i].boardPosLoc = 0;
        locations[i].locRow = Word1;
        locations[i].locSearchFlag = false;
    }
}

// deep copy constructor
Cottage::Cottage(const Cottage& other)
{
    // old dma code
    // locations = new Location[other.locationCount];
    locationCount = other.locationCount;
    locations.resize(locationCount);
    for (int i = 0; i < locationCount; i++)
    {
        locations[i] = other.locations[i];
    }
}

// deep copy assignment
Cottage& Cottage::operator=(const Cottage& other)
{
    // self assign check
    if (this == &other)
    {
        return *this;
    }
    // old dma code
    // delete[] locations;
    // locations = new Location[other.locationCount];
    locationCount = other.locationCount;
    locations.resize(locationCount);
    for (int i = 0; i < locationCount; i++)
    {
        locations[i] = other.locations[i];
    }
    return *this;
}

// destructor
Cottage::~Cottage()
{
    // old dma code
    // delete[] locations;
    // locations = NULL;
    // template array delete itself
}

// read locations file
void Cottage::loadLocations(string fileName, int profileColumn)
{
    ifstream file(fileName.c_str());
    if (file.is_open() == false)
    {
        throw FileException(fileName + " was not found");
    }
    string line;
    string parts[9];
    int index = 0;
    // skip heading
    getline(file, line);
    while (getline(file, line))
    {
        // skip empty line
        if (line.length() == 0)
        {
            continue;
        }
        if (index >= TOTAL_LOCATIONS)
        {
            throw FileException(fileName + " is corrupted it has more than 7 locations");
        }
        int partsCount = splitLine(line, parts, 9);
        if (partsCount != 9)
        {
            throw FileException(fileName + " is corrupted");
        }
        if (isNumber(parts[1]) == false)
        {
            throw FileException(fileName + " has a wrong position");
        }
        int position = atoi(parts[1].c_str());
        if (position < 1 || position > Scrabble::WORD1_SIZE)
        {
            throw FileException(fileName + " has a wrong position");
        }
        string letter = toUpperText(parts[2 + profileColumn]);
        if (letter.length() != 1)
        {
            throw FileException(fileName + " has a wrong letter");
        }
        setLocation(index, parts[0], letter[0], position);
        index++;
    }
    file.close();
    if (index != TOTAL_LOCATIONS)
    {
        throw FileException(fileName + " is corrupted it must have 7 locations");
    }
}

// set location
void Cottage::setLocation(int index, string name, char letter, int position)
{
    locations[index].locName = name;
    locations[index].letterClueLoc = letter;
    locations[index].boardPosLoc = position;
    locations[index].locRow = Word1;
    locations[index].locSearchFlag = false;
}

int Cottage::getLocationCount() const
{
    return locationCount;
}

// searched or not
bool Cottage::isSearched(int index) const
{
    return locations[index].locSearchFlag;
}

string Cottage::getLocationName(int index) const
{
    return locations[index].locName;
}

// search location
Clue Cottage::searchLocation(int index)
{
    locations[index].locSearchFlag = true;
    return getLocationClue(index);
}

// get location clue
Clue Cottage::getLocationClue(int index) const
{
    Clue clue;
    clue.clueLetter = locations[index].letterClueLoc;
    clue.cluePosition = locations[index].boardPosLoc;
    clue.clueRow = locations[index].locRow;
    return clue;
}

// show locations
void Cottage::displayLocations() const
{
    cout << endl;
    cout << "Location Menu" << endl;
    for (int i = 0; i < locationCount; i++)
    {
        cout << "[" << i + 1 << "] " << locations[i] << " ";
        if (locations[i].locSearchFlag == true)
        {
            cout << "Searched" << endl;
        }
        else
        {
            cout << "NOT Searched" << endl;
        }
    }
    cout << "[0] Go back" << endl;
}

// scrabble class

// make jagged board
Scrabble::Scrabble()
{
    // old dma code
    // board = new Tile*[TOTAL_ROWS];
    // board[0] = new Tile[WORD1_SIZE];
    // board[1] = new Tile[WORD2_SIZE];
    board = new DynamicArray<Tile>[TOTAL_ROWS];
    board[0].resize(WORD1_SIZE);
    board[1].resize(WORD2_SIZE);
    word1 = "";
    word2 = "";
    clearBoard();
}

// deep copy constructor
Scrabble::Scrabble(const Scrabble& other)
{
    // old dma code
    // board = new Tile*[TOTAL_ROWS];
    // board[0] = new Tile[WORD1_SIZE];
    // board[1] = new Tile[WORD2_SIZE];
    board = new DynamicArray<Tile>[TOTAL_ROWS];
    for (int row = 0; row < TOTAL_ROWS; row++)
    {
        board[row].resize(other.board[row].getSize());
        for (int col = 0; col < board[row].getSize(); col++)
        {
            board[row][col] = other.board[row][col];
        }
    }
    word1 = other.word1;
    word2 = other.word2;
}

// deep copy assignment
Scrabble& Scrabble::operator=(const Scrabble& other)
{
    // self assign check
    if (this == &other)
    {
        return *this;
    }
    // old dma code
    // delete[] board[0];
    // delete[] board[1];
    // delete[] board;
    delete[] board;
    board = new DynamicArray<Tile>[TOTAL_ROWS];
    for (int row = 0; row < TOTAL_ROWS; row++)
    {
        board[row].resize(other.board[row].getSize());
        for (int col = 0; col < board[row].getSize(); col++)
        {
            board[row][col] = other.board[row][col];
        }
    }
    word1 = other.word1;
    word2 = other.word2;
    return *this;
}

// destructor
Scrabble::~Scrabble()
{
    // old dma code
    // delete[] board[0];
    // delete[] board[1];
    delete[] board;
    board = NULL;
}

// set words
void Scrabble::setWords(string first, string second)
{
    word1 = toUpperText(first);
    word2 = toUpperText(second);
}

string Scrabble::getWord(WordRow row) const
{
    if (row == Word1)
    {
        return word1;
    }
    return word2;
}

int Scrabble::getRowSize(WordRow row) const
{
    return board[row].getSize();
}

// check position
bool Scrabble::isValidPosition(WordRow row, int position) const
{
    if (position >= 1 && position <= getRowSize(row))
    {
        return true;
    }
    return false;
}

// check filled
bool Scrabble::isSlotFilled(WordRow row, int position) const
{
    return board[row][position - 1].filled;
}

// place letter on board
void Scrabble::placeLetter(Clue clue)
{
    if (isRowComplete(clue.clueRow) == true)
    {
        throw WordCompleteException("this word row is already complete");
    }
    if (isValidPosition(clue.clueRow, clue.cluePosition) == false)
    {
        throw InvalidPositionException("this position does not exist on the row");
    }
    if (isSlotFilled(clue.clueRow, clue.cluePosition) == true)
    {
        throw SlotFilledException("this position already has a letter");
    }
    board[clue.clueRow][clue.cluePosition - 1].tileLetter = clue.clueLetter;
    board[clue.clueRow][clue.cluePosition - 1].filled = true;
}

// check row complete
bool Scrabble::isRowComplete(WordRow row) const
{
    for (int i = 0; i < getRowSize(row); i++)
    {
        if (board[row][i].filled == false)
        {
            return false;
        }
    }
    return true;
}

// get row letters
string Scrabble::getRowLetters(WordRow row) const
{
    string letters = "";
    for (int i = 0; i < getRowSize(row); i++)
    {
        if (board[row][i].filled == true)
        {
            letters = letters + board[row][i].tileLetter;
        }
        else
        {
            letters = letters + " ";
        }
    }
    return letters;
}

// check word using equal operator
bool Scrabble::checkWord(WordRow row, string guess) const
{
    string target = getWord(row);
    if ((int)guess.length() != getRowSize(row) || (int)target.length() != getRowSize(row))
    {
        return false;
    }
    for (int i = 0; i < getRowSize(row); i++)
    {
        Tile clueTile;
        clueTile.tileLetter = target[i];
        clueTile.filled = true;
        // match with clue file
        if ((board[row][i] == clueTile) == false)
        {
            return false;
        }
        // match with typed word
        if ((board[row][i] == guess[i]) == false)
        {
            return false;
        }
    }
    return true;
}

// show board
void Scrabble::displayBoard() const
{
    cout << *this;
}

// clear board
void Scrabble::clearBoard()
{
    for (int row = 0; row < TOTAL_ROWS; row++)
    {
        for (int col = 0; col < board[row].getSize(); col++)
        {
            board[row][col].tileLetter = ' ';
            board[row][col].filled = false;
        }
    }
}

// print board
ostream& operator<<(ostream& out, const Scrabble& game)
{
    out << "Scrabble Board" << endl;
    for (int row = 0; row < Scrabble::TOTAL_ROWS; row++)
    {
        WordRow currentRow = Word1;
        if (row == 1)
        {
            currentRow = Word2;
        }
        out << "Word " << row + 1 << ": ";
        for (int col = 0; col < game.board[row].getSize(); col++)
        {
            out << game.board[row][col] << " ";
        }
        if (game.isRowComplete(currentRow) == true)
        {
            out << " COMPLETE";
        }
        out << endl;
    }
    return out;
}

// read words
istream& operator>>(istream& in, Scrabble& game)
{
    string first;
    string second;
    in >> first;
    in >> second;
    game.setWords(first, second);
    return in;
}

// tile rack class

// default rack
TileRack::TileRack()
{
    // old dma code
    // tiles = new Tile[8];
    // tilePositions = new int[8];
    capacity = 8;
    count = 0;
    tiles.resize(capacity);
    tilePositions.resize(capacity);
    clearRack();
}

// rack with size
TileRack::TileRack(int rackCapacity)
{
    // old dma code
    // tiles = new Tile[rackCapacity];
    // tilePositions = new int[rackCapacity];
    if (rackCapacity < 1)
    {
        rackCapacity = 1;
    }
    capacity = rackCapacity;
    count = 0;
    tiles.resize(capacity);
    tilePositions.resize(capacity);
    clearRack();
}

// deep copy constructor
TileRack::TileRack(const TileRack& other)
{
    // old dma code
    // tiles = new Tile[other.capacity];
    // tilePositions = new int[other.capacity];
    capacity = other.capacity;
    count = other.count;
    tiles.resize(capacity);
    tilePositions.resize(capacity);
    for (int i = 0; i < capacity; i++)
    {
        tiles[i] = other.tiles[i];
        tilePositions[i] = other.tilePositions[i];
    }
}

// deep copy assignment
TileRack& TileRack::operator=(const TileRack& other)
{
    // self assign check
    if (this == &other)
    {
        return *this;
    }
    // old dma code
    // delete[] tiles;
    // delete[] tilePositions;
    // tiles = new Tile[other.capacity];
    // tilePositions = new int[other.capacity];
    capacity = other.capacity;
    count = other.count;
    tiles.resize(capacity);
    tilePositions.resize(capacity);
    for (int i = 0; i < capacity; i++)
    {
        tiles[i] = other.tiles[i];
        tilePositions[i] = other.tilePositions[i];
    }
    return *this;
}

// destructor
TileRack::~TileRack()
{
    // old dma code
    // delete[] tiles;
    // delete[] tilePositions;
    // template array delete itself
}

bool TileRack::isFull() const
{
    if (count >= capacity)
    {
        return true;
    }
    return false;
}

bool TileRack::isEmpty() const
{
    if (count == 0)
    {
        return true;
    }
    return false;
}

int TileRack::getCount() const
{
    return count;
}

int TileRack::getCapacity() const
{
    return capacity;
}

// add letter
void TileRack::addTile(char letter, int position)
{
    if (isFull() == true)
    {
        throw RackFullException("no space left in the rack");
    }
    tiles[count].tileLetter = letter;
    tiles[count].filled = true;
    tilePositions[count] = position;
    count++;
}

// remove letter and shift
bool TileRack::removeLetter(char letter)
{
    if (isEmpty() == true)
    {
        throw RackEmptyException("there is no letter to remove");
    }
    int foundIndex = -1;
    for (int i = 0; i < count; i++)
    {
        if (tiles[i] == letter && foundIndex == -1)
        {
            foundIndex = i;
        }
    }
    if (foundIndex == -1)
    {
        return false;
    }
    for (int i = foundIndex; i < count - 1; i++)
    {
        tiles[i] = tiles[i + 1];
        tilePositions[i] = tilePositions[i + 1];
    }
    count--;
    tiles[count].tileLetter = ' ';
    tiles[count].filled = false;
    tilePositions[count] = 0;
    return true;
}

// clear rack
void TileRack::clearRack()
{
    count = 0;
    for (int i = 0; i < capacity; i++)
    {
        tiles[i].tileLetter = ' ';
        tiles[i].filled = false;
        tilePositions[i] = 0;
    }
}

// get letters
string TileRack::getLetters() const
{
    string letters = "";
    for (int i = 0; i < count; i++)
    {
        letters = letters + tiles[i].tileLetter;
    }
    return letters;
}

// letters by position
string TileRack::getLettersByPosition() const
{
    string letters = "";
    for (int position = 1; position <= capacity; position++)
    {
        bool found = false;
        for (int i = 0; i < count; i++)
        {
            if (tilePositions[i] == position && found == false)
            {
                letters = letters + tiles[i].tileLetter;
                found = true;
            }
        }
        if (found == false)
        {
            letters = letters + "_";
        }
    }
    return letters;
}

// show rack
void TileRack::displayRack() const
{
    if (isEmpty() == true)
    {
        cout << "empty" << endl;
        return;
    }
    for (int i = 0; i < count; i++)
    {
        cout << tiles[i].tileLetter << " at " << tilePositions[i];
        if (i < count - 1)
        {
            cout << "   ";
        }
    }
    cout << endl;
}

// plus operator to merge racks
TileRack operator+(const TileRack& first, const TileRack& second)
{
    TileRack merged(first.capacity + second.capacity + 1);
    string firstWord = first.getLettersByPosition();
    string secondWord = second.getLettersByPosition();
    int position = 1;
    for (int i = 0; i < (int)firstWord.length(); i++)
    {
        merged.addTile(firstWord[i], position);
        position++;
    }
    merged.addTile(' ', position);
    position++;
    for (int i = 0; i < (int)secondWord.length(); i++)
    {
        merged.addTile(secondWord[i], position);
        position++;
    }
    return merged;
}

// score board class

ScoreBoard::ScoreBoard()
{
    fileName = "scoreBoard.txt";
}

ScoreBoard::ScoreBoard(string name)
{
    fileName = name;
}

// add score
void ScoreBoard::addScore(string detectiveName, string result, int credibility, int turnsLeft, string culprit)
{
    // check file exist for heading
    ifstream checkFile(fileName.c_str());
    bool fileExists = checkFile.is_open();
    checkFile.close();

    ofstream file(fileName.c_str(), ios::app);
    if (file.is_open() == false)
    {
        throw FileException(fileName + " could not be opened for saving");
    }
    if (fileExists == false)
    {
        file << "Detective|Result|Credibility|Turns_Left|Culprit|Date" << endl;
    }
    file << detectiveName << "|" << result << "|" << credibility << "|";
    // zero before one digit turns
    if (turnsLeft < 10)
    {
        file << "0";
    }
    file << turnsLeft << "|" << culprit << "|";
    // get todays date
    time_t now = time(0);
    tm* today = localtime(&now);
    int day = today->tm_mday;
    int month = today->tm_mon + 1;
    int year = today->tm_year % 100;
    if (day < 10)
    {
        file << "0";
    }
    file << day << "-";
    if (month < 10)
    {
        file << "0";
    }
    file << month << "-";
    if (year < 10)
    {
        file << "0";
    }
    file << year << endl;
    file.close();
}

// show scores
void ScoreBoard::displayScores() const
{
    ifstream file(fileName.c_str());
    if (file.is_open() == false)
    {
        throw FileException(fileName + " was not found so no game has been saved yet");
    }
    string line;
    string parts[6];
    int lineNumber = 0;
    cout << endl;
    cout << "Leader Board" << endl;
    while (getline(file, line))
    {
        lineNumber++;
        if (line.length() == 0)
        {
            continue;
        }
        int partsCount = splitLine(line, parts, 6);
        if (partsCount != 6)
        {
            throw FileException(fileName + " is corrupted");
        }
        cout << parts[0] << "   " << parts[1] << "   " << parts[2] << "   " << parts[3] << "   " << parts[4] << "   " << parts[5] << endl;
    }
    file.close();
}

// game engine class

// singleton null
GameEngine* GameEngine::instance = NULL;

// private constructor
GameEngine::GameEngine() : locationRack(Cottage::TOTAL_LOCATIONS), characterRack(TOTAL_PEOPLE)
{
    scoreBoard = NULL;
    people = NULL;
    peopleCount = 0;
    culpritProfile = 0;
    culpritRole = "";
    culpritName = "";
    maxTurns = 25;
    startCredibility = 100;
    wrongTurnPenalty = 5;
    wrongWordPenalty = 10;
    word1Solved = false;
    word2Solved = false;
    state = Menu;
}

// get singleton object
GameEngine* GameEngine::getInstance()
{
    if (instance == NULL)
    {
        instance = new GameEngine();
    }
    return instance;
}

// delete singleton
void GameEngine::destroyInstance()
{
    delete instance;
    instance = NULL;
}

// destructor
GameEngine::~GameEngine()
{
    freePeople();
}

// set score board
void GameEngine::setScoreBoard(ScoreBoard* board)
{
    scoreBoard = board;
}

// show title
void GameEngine::showTitle() const
{
    cout << "THE LOCKER HEIST" << endl;
    cout << "A Detective Game backed by Principles of OOP" << endl;
    cout << endl;
    cout << "A wealthy business owner hosted a party at his cottage" << endl;
    cout << "His locker hidden behind a bookshelf in the Study Room was robbed" << endl;
    cout << "Eight people were in the cottage and one of the seven suspects is the culprit" << endl;
    cout << "You are the detective and you have to find the culprit before your credibility runs out" << endl;
}

// show about file
void GameEngine::showAbout() const
{
    ifstream file("about.txt");
    if (file.is_open() == false)
    {
        throw FileException("about.txt was not found");
    }
    string line;
    cout << endl;
    while (getline(file, line))
    {
        cout << line << endl;
    }
    file.close();
}

// show rules file
void GameEngine::showRules() const
{
    ifstream file("rules.txt");
    if (file.is_open() == false)
    {
        throw FileException("rules.txt was not found");
    }
    string line;
    cout << endl;
    cout << "Game Rules" << endl;
    while (getline(file, line))
    {
        if (line.length() == 0)
        {
            continue;
        }
        cout << line << endl;
    }
    cout << "Victim needs credibility 80 Partners 50 PA 35 Child 75 and House Help has no limit" << endl;
    cout << "Viewing the Scrabble Board does not use a turn" << endl;
    file.close();
}

// show main menu
void GameEngine::showMainMenu() const
{
    cout << endl;
    cout << "Main Menu" << endl;
    cout << "[" << NewGame << "] New Game" << endl;
    cout << "[" << LeaderBoard << "] View Leader Board" << endl;
    cout << "[" << About << "] About" << endl;
    cout << "[" << Rules << "] Rules" << endl;
    cout << "[" << ExitGame << "] Exit" << endl;
    cout << "Enter your choice: ";
}

// show game menu
void GameEngine::showGameMenu() const
{
    cout << endl;
    cout << "Game Menu" << endl;
    cout << "[1] Visit a Location" << endl;
    cout << "[2] Interview a Person" << endl;
    cout << "[3] View Scrabble Board free and no turn used" << endl;
    cout << "[4] Form a Word" << endl;
    cout << "[5] Accuse a Suspect" << endl;
    cout << "[6] Quit" << endl;
    cout << "Enter your choice: ";
}

// show score board
void GameEngine::showScoreBoard() const
{
    if (scoreBoard == NULL)
    {
        throw GameException("score board is not connected");
    }
    scoreBoard->displayScores();
}

// read rules file use default if missing
void GameEngine::loadRules()
{
    maxTurns = 25;
    startCredibility = 100;
    wrongTurnPenalty = 5;
    wrongWordPenalty = 10;

    ifstream file("rules.txt");
    if (file.is_open() == false)
    {
        cout << "rules.txt was not found so default rules are used" << endl;
        return;
    }
    string line;
    while (getline(file, line))
    {
        // find equal sign
        int equalIndex = -1;
        for (int i = 0; i < (int)line.length(); i++)
        {
            if (line[i] == '=' && equalIndex == -1)
            {
                equalIndex = i;
            }
        }
        if (equalIndex == -1)
        {
            continue;
        }
        string name = line.substr(0, equalIndex);
        string valueText = line.substr(equalIndex + 1);
        bool numberOk = isNumber(valueText);
        int value = atoi(valueText.c_str());
        // make penalty positive
        if (value < 0)
        {
            value = -value;
        }
        if (name == "Max_Turns" || name == "Starting_Credibility" || name == "Every_Wrong_Turn" || name == "Every_Wrong_Word")
        {
            if (numberOk == false || value == 0)
            {
                cout << "rules.txt has a corrupt value for " << name << " so default is used" << endl;
                continue;
            }
        }
        if (name == "Max_Turns")
        {
            maxTurns = value;
        }
        else if (name == "Starting_Credibility")
        {
            startCredibility = value;
        }
        else if (name == "Every_Wrong_Turn")
        {
            wrongTurnPenalty = value;
        }
        else if (name == "Every_Wrong_Word")
        {
            wrongWordPenalty = value;
        }
    }
    file.close();
}

// read clue file and pick culprit
void GameEngine::loadClues()
{
    ifstream file("clue.txt");
    if (file.is_open() == false)
    {
        throw FileException("clue.txt was not found");
    }
    string roles[TOTAL_PROFILES];
    string firstWords[TOTAL_PROFILES];
    string secondWords[TOTAL_PROFILES];
    string parts[3];
    string line;
    int count = 0;
    // skip heading
    getline(file, line);
    while (getline(file, line))
    {
        if (line.length() == 0)
        {
            continue;
        }
        if (count >= TOTAL_PROFILES)
        {
            throw FileException("clue.txt is corrupted it has more than 7 profiles");
        }
        int partsCount = splitLine(line, parts, 3);
        if (partsCount != 3)
        {
            throw FileException("clue.txt is corrupted");
        }
        roles[count] = parts[0];
        firstWords[count] = toUpperText(parts[1]);
        secondWords[count] = toUpperText(parts[2]);
        if ((int)firstWords[count].length() != Scrabble::WORD1_SIZE || (int)secondWords[count].length() != Scrabble::WORD2_SIZE)
        {
            throw FileException("clue.txt word size is wrong");
        }
        count++;
    }
    file.close();
    if (count != TOTAL_PROFILES)
    {
        throw FileException("clue.txt is corrupted it must have 7 profiles");
    }
    // random culprit
    culpritProfile = rand() % TOTAL_PROFILES;
    culpritRole = roles[culpritProfile];
    // set words in scrabble
    scrabble.setWords(firstWords[culpritProfile], secondWords[culpritProfile]);
}

// make object by role
Character* GameEngine::createCharacter(string name, string role, string nation, char letter, int position)
{
    if (role == "Victim")
    {
        return new Victim(name, role, nation, letter, position);
    }
    if (role == "Cook" || role == "Guard" || role == "Servant")
    {
        return new HouseHelp(name, role, nation, letter, position);
    }
    if (role == "Partner 1" || role == "Partner 2")
    {
        return new Partner(name, role, nation, letter, position);
    }
    if (role == "PA")
    {
        return new PA(name, role, nation, letter, position);
    }
    if (role == "Child")
    {
        return new OwnerChild(name, role, nation, letter, position);
    }
    return NULL;
}

// delete characters
void GameEngine::freePeople()
{
    if (people != NULL)
    {
        for (int i = 0; i < peopleCount; i++)
        {
            delete people[i];
            people[i] = NULL;
        }
        delete[] people;
        people = NULL;
    }
    peopleCount = 0;
}

// read characters file
void GameEngine::loadCharacters()
{
    freePeople();
    ifstream file("characters.txt");
    if (file.is_open() == false)
    {
        throw FileException("characters.txt was not found");
    }
    people = new Character * [TOTAL_PEOPLE];
    for (int i = 0; i < TOTAL_PEOPLE; i++)
    {
        people[i] = NULL;
    }
    string parts[12];
    string line;
    // skip heading
    getline(file, line);
    while (getline(file, line))
    {
        if (line.length() == 0)
        {
            continue;
        }
        if (peopleCount >= TOTAL_PEOPLE)
        {
            throw FileException("characters.txt is corrupted it has more than 8 people");
        }
        int partsCount = splitLine(line, parts, 12);
        if (partsCount != 12)
        {
            throw FileException("characters.txt is corrupted");
        }
        if (isNumber(parts[3]) == false)
        {
            throw FileException("characters.txt has a wrong position");
        }
        int position = atoi(parts[3].c_str());
        if (position < 1 || position > Scrabble::WORD2_SIZE)
        {
            throw FileException("characters.txt has a wrong position");
        }
        string letter = toUpperText(parts[4 + culpritProfile]);
        if (letter.length() != 1)
        {
            throw FileException("characters.txt has a wrong letter");
        }
        Character* person = createCharacter(parts[0], parts[1], parts[2], letter[0], position);
        if (person == NULL)
        {
            throw FileException("characters.txt has an unknown role " + parts[1]);
        }
        people[peopleCount] = person;
        peopleCount++;
    }
    file.close();
    if (peopleCount != TOTAL_PEOPLE)
    {
        throw FileException("characters.txt is corrupted it must have 8 people");
    }
    // set culprit using friend
    int matches = 0;
    for (int i = 0; i < peopleCount; i++)
    {
        if (people[i]->characterRole == culpritRole && people[i]->isSuspect() == true)
        {
            people[i]->isCulprit = true;
            culpritName = people[i]->characterName;
            matches++;
        }
    }
    if (matches != 1)
    {
        throw FileException("culprit role " + culpritRole + " was not found in characters.txt");
    }
}

// check name
bool GameEngine::isValidName(string name) const
{
    if (name.length() == 0)
    {
        return false;
    }
    for (int i = 0; i < (int)name.length(); i++)
    {
        if (name[i] == ' ')
        {
            return false;
        }
    }
    return true;
}

// ask name
string GameEngine::askDetectiveName()
{
    cout << endl;
    cout << "Enter detective name without spaces and use _ or . for space: ";
    string name = readLine();
    if (isValidName(name) == false)
    {
        throw InvalidInputException("name cannot be empty or have spaces so use _ or . instead");
    }
    return name;
}

// start new game
void GameEngine::startNewGame(string detectiveName)
{
    state = Menu;
    loadRules();
    detective = Detective(detectiveName, startCredibility);
    // new objects
    cottage = Cottage();
    scrabble = Scrabble();
    locationRack.clearRack();
    characterRack.clearRack();
    word1Solved = false;
    word2Solved = false;
    loadClues();
    cottage.loadLocations("locations.txt", culpritProfile);
    loadCharacters();
    state = Playing;
    cout << "A culprit has been secretly chosen and the game begins" << endl;
}

// show status
void GameEngine::showStatus() const
{
    cout << endl;
    cout << "Detective: " << detective.getName() << "  Credibility: " << detective.getCredibility() << "  Turns used: " << detective.getTurns() << " of " << maxTurns << endl;
    cout << "Word 1 Rack: ";
    locationRack.displayRack();
    cout << "Word 2 Rack: ";
    characterRack.displayRack();
}

// next turn
void GameEngine::nextTurn()
{
    detective.setTurns(detective.getTurns() + 1);
    cout << "Turn " << detective.getTurns() << endl;
}

// visit location
void GameEngine::visitLocation()
{
    bool goBack = false;
    while (goBack == false)
    {
        cottage.displayLocations();
        cout << "Pick a location: ";
        int pick = readChoice(0, cottage.getLocationCount());
        if (pick == 0)
        {
            goBack = true;
        }
        else
        {
            int index = pick - 1;
            if (cottage.isSearched(index) == false)
            {
                cout << "You have NOT searched the " << cottage.getLocationName(index) << " yet" << endl;
                cout << "Search? (Y/N): ";
                if (readYesNo() == true)
                {
                    nextTurn();
                    Clue clue = cottage.searchLocation(index);
                    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition << " of Word 1" << endl;
                    scrabble.placeLetter(clue);
                    locationRack.addTile(clue.clueLetter, clue.cluePosition);
                    cout << "Letter has been placed on the board" << endl;
                    goBack = true;
                }
            }
            else
            {
                cout << "The " << cottage.getLocationName(index) << " has already been searched" << endl;
                cout << "Search it again? (Y/N): ";
                if (readYesNo() == true)
                {
                    nextTurn();
                    Clue clue = cottage.getLocationClue(index);
                    cout << "This location gave letter " << clue.clueLetter << " at position " << clue.cluePosition << " of Word 1" << endl;
                    goBack = true;
                }
            }
        }
    }
}

// show people
void GameEngine::displayPeople() const
{
    cout << endl;
    cout << "Character Menu" << endl;
    for (int i = 0; i < peopleCount; i++)
    {
        cout << "[" << i + 1 << "] " << people[i]->getName() << " (" << people[i]->getRole() << ") ";
        if (people[i]->isInterviewed() == true)
        {
            cout << "Interviewed" << endl;
        }
        else
        {
            cout << "NOT Interviewed" << endl;
        }
    }
    cout << "[0] Go back" << endl;
}

// interview person
void GameEngine::interviewPerson()
{
    bool goBack = false;
    while (goBack == false)
    {
        displayPeople();
        cout << "Pick a person: ";
        int pick = readChoice(0, peopleCount);
        if (pick == 0)
        {
            goBack = true;
        }
        else
        {
            // base pointer for polymorphism
            Character* person = people[pick - 1];
            if (person->isInterviewed() == false)
            {
                cout << "You have NOT interviewed " << person->getName() << " yet" << endl;
                cout << "Interview? (Y/N): ";
                if (readYesNo() == true)
                {
                    nextTurn();
                    // check credibility
                    if (person->canBeInterviewed(detective.getCredibility()) == false)
                    {
                        detective.reduceCredibility(wrongTurnPenalty);
                        cout << person->getName() << " needs credibility " << person->getRequiredCredibility() << " or more" << endl;
                        cout << "You lost " << wrongTurnPenalty << " credibility" << endl;
                        throw LowCredibilityException("credibility is too low for this person");
                    }
                    person->display();
                    person->setInterviewed(true);
                    Clue clue = person->getClue();
                    cout << "Letter " << clue.clueLetter << " collected at position " << clue.cluePosition << " of Word 2" << endl;
                    scrabble.placeLetter(clue);
                    characterRack.addTile(clue.clueLetter, clue.cluePosition);
                    cout << "Letter has been placed on the board" << endl;
                    goBack = true;
                }
            }
            else
            {
                cout << person->getName() << " has already been interviewed" << endl;
                cout << "Interview again? (Y/N): ";
                if (readYesNo() == true)
                {
                    nextTurn();
                    Clue clue = person->getClue();
                    cout << person->getName() << " gave letter " << clue.clueLetter << " at position " << clue.cluePosition << " of Word 2" << endl;
                    goBack = true;
                }
            }
        }
    }
}

// view board no turn
void GameEngine::viewBoard() const
{
    cout << endl;
    scrabble.displayBoard();
}

// form word
void GameEngine::formWord()
{
    cout << endl;
    scrabble.displayBoard();
    cout << "Which word do you want to form" << endl;
    cout << "[1] Word 1";
    if (word1Solved == true)
    {
        cout << " Solved";
    }
    cout << endl;
    cout << "[2] Word 2";
    if (word2Solved == true)
    {
        cout << " Solved";
    }
    cout << endl;
    cout << "[0] Go back" << endl;
    cout << "Enter your choice: ";
    int pick = readChoice(0, 2);
    if (pick == 0)
    {
        return;
    }
    WordRow row = Word1;
    bool alreadySolved = word1Solved;
    if (pick == 2)
    {
        row = Word2;
        alreadySolved = word2Solved;
    }
    if (alreadySolved == true)
    {
        throw InvalidInputException("this word is already solved");
    }
    nextTurn();
    if (scrabble.isRowComplete(row) == false)
    {
        throw WordIncompleteException("collect all letters of this word first");
    }
    cout << "Type the word: ";
    string guess = toUpperText(readLine());
    if (scrabble.checkWord(row, guess) == false)
    {
        detective.reduceCredibility(wrongWordPenalty);
        cout << "You lost " << wrongWordPenalty << " credibility" << endl;
        throw InvalidWordException(guess + " is not correct");
    }
    cout << "Correct " << guess << " is the right word" << endl;
    if (row == Word1)
    {
        word1Solved = true;
    }
    else
    {
        word2Solved = true;
    }
    if (word1Solved == true && word2Solved == true)
    {
        revealCulprit();
    }
}

// show culprit
void GameEngine::revealCulprit() const
{
    // merge racks
    TileRack finalClue = locationRack + characterRack;
    cout << endl;
    cout << "Both words solved" << endl;
    cout << "Final clue from both racks: " << finalClue.getLetters() << endl;
    cout << "Word 1 is " << scrabble.getWord(Word1) << " and Word 2 is " << scrabble.getWord(Word2) << endl;
    cout << "The culprit is " << culpritName << " the " << culpritRole << endl;
    cout << "Now choose Accuse a Suspect to win the game" << endl;
}

// accuse suspect
void GameEngine::accuseSuspect()
{
    int suspectIndexes[TOTAL_PEOPLE];
    int suspectCount = 0;
    cout << endl;
    cout << "Accuse a Suspect" << endl;
    for (int i = 0; i < peopleCount; i++)
    {
        // victim not shown
        if (people[i]->isSuspect() == true)
        {
            suspectIndexes[suspectCount] = i;
            suspectCount++;
            cout << "[" << suspectCount << "] " << people[i]->getName() << " (" << people[i]->getRole() << ")" << endl;
        }
    }
    cout << "[0] Go back" << endl;
    cout << "Pick a suspect: ";
    int pick = readChoice(0, suspectCount);
    if (pick == 0)
    {
        return;
    }
    nextTurn();
    Character* accused = people[suspectIndexes[pick - 1]];
    cout << "Accuse: " << accused->getName() << " (" << accused->getRole() << ")" << endl;
    if (accused->getIsCulprit() == true)
    {
        cout << accused->getName() << " is the culprit" << endl;
        state = Won;
    }
    else
    {
        detective.reduceCredibility(wrongTurnPenalty);
        cout << "You lost " << wrongTurnPenalty << " credibility" << endl;
        throw WrongAccusationException(accused->getName() + " is not the culprit");
    }
}

// quit game
void GameEngine::quitGame()
{
    cout << "Quit game it will count as LOSE (Y/N): ";
    if (readYesNo() == true)
    {
        cout << "You quit the game" << endl;
        state = Lost;
    }
}

// check lose
void GameEngine::checkGameOver()
{
    if (state != Playing)
    {
        return;
    }
    if (detective.getCredibility() <= 0)
    {
        cout << "Your credibility is zero" << endl;
        state = Lost;
    }
    else if (detective.getTurns() >= maxTurns)
    {
        cout << "You have used all " << maxTurns << " turns" << endl;
        state = Lost;
    }
}

// show win or lose and save
void GameEngine::endGame()
{
    string result = "LOSE";
    if (state == Won)
    {
        result = "WIN";
    }
    int turnsLeft = maxTurns - detective.getTurns();
    if (turnsLeft < 0)
    {
        turnsLeft = 0;
    }
    cout << endl;
    cout << detective.getName() << " " << result << endl;
    cout << "Final credibility: " << detective.getCredibility() << "  Turns used: " << detective.getTurns() << "  Culprit: " << culpritRole << " " << culpritName << endl;
    if (scoreBoard == NULL)
    {
        throw GameException("leader board is not connected so result was not saved");
    }
    scoreBoard->addScore(detective.getName(), result, detective.getCredibility(), turnsLeft, replaceCharacter(culpritRole, ' ', '_'));
    cout << "Result saved in the leader board" << endl;
}

GameState GameEngine::getState() const
{
    return state;
}

void GameEngine::setState(GameState newState)
{
    state = newState;
}
