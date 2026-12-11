
// CIS 142 Introduction to C++
// Assignment: Noah's Ark hw10
// By: Juan Chuchuca
// Due Date: 12/11/2026
// This program helps keep track of animals on a Noah's Ark game over a period of 36 months with set conditions
// Some additional game features:
// the older animals have a higher chance of dying, random gender assigned for the newborn animals, there's a given population counter
// there is birth and death announcements and the ability to save and load game progress.

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <cstdlib>
#include <ctime>
using namespace std;

// required game conditions (50 animals and 36 months)
const int MAX_ANIMALS = 50;
const int MAX_MONTHS = 36;

const string SAVE_FILE = "NoahsArkSave.txt";

class Animal
{
public:
    string species;
    string type;
    string gender;
    int age;

    // constructor for creating animals
    Animal(string s, string t, string g, int a)
    {
        species = s;
        type = t;
        gender = g;
        age = a;
    }

    // this determines how often each animal can reproduce
    int breedingtimes()
    {
        if (type == "mammal")
            return 12;
        else if (type == "fish")
            return 6;
        else
            return 9;
    }

    // Older animals having a higher chance of dying based on age (in months)
    int deathchance()
    {
        if (age < 12)
            return 1;
        else if (age < 24)
            return 2;
        else if (age < 36)
            return 4;
        else
            return 6;
    }
};

// Each animal species and what type of animal 
string speciesList[] = {
    "cat", "dog", "goldfish",
    "shark", "eagle", "parakeet"
};

string typeList[] = {
    "mammal", "mammal", "fish",
    "fish", "bird", "bird"
};

// The starting population of 12 animals (beggining has to start with 2 of each animal)
void startgame(vector<Animal>& animals)
{
    animals.clear();

    for (int i = 0; i < 6; i++)
    {
        animals.push_back(
            Animal(speciesList[i], typeList[i], "male", 0));

        animals.push_back(
            Animal(speciesList[i], typeList[i], "female", 0));
    }
}

// Shows the current animal inventory
void showInv(vector<Animal>& animals)
{
    cout << "\n--- Your total animal inventory ---\n";

    for (int i = 0; i < animals.size(); i++)
    {
        cout << "Animal #" << i + 1
             << ": I am a " << animals[i].gender
             << " " << animals[i].species
             << ", " << animals[i].age
             << " months old." << endl;
    }
    cout << "\nCurrent total animals: "
         << animals.size() << "/" << MAX_ANIMALS << endl;
}

// Checks whether every species can still reproduce
bool checkSurvival(vector<Animal>& animals)
{
    for (int i = 0; i < 6; i++)
    {
        bool maleFound = false;
        bool femaleFound = false;

        for (int j = 0; j < animals.size(); j++)
        {
            if (animals[j].species == speciesList[i])
            {
                if (animals[j].gender == "male")
                    maleFound = true;

                if (animals[j].gender == "female")
                    femaleFound = true;
            }
        }

        // Checks if a species is extinct
        if (!maleFound && !femaleFound)
        {
            cout << "\nThe " << speciesList[i]
                 << " species is now  extinct." << endl;

            return false;
        }

        // Checks if a species can still reproduce
        if (!maleFound || !femaleFound)
        {
            cout << "\nThe " << speciesList[i]
                 << " species can't reproduce anymore." << endl;

            return false;
        }
    }

    return true;
}

// Advances the game by one month
bool nextmonth(vector<Animal>& animals, int& month)
{
    month++;

    // this increases the age of every animal
    for (int i = 0; i < animals.size(); i++)
    {
        animals[i].age++;
    }

    // Checking to see any animal deaths based on their age
    for (int i = static_cast<int>(animals.size()) - 1;
         i >= 0; i--)
    {
        if (rand() % 100 < animals[i].deathchance())
        {
            cout << "\nA " << animals[i].gender
                 << " " << animals[i].species
                 << " is dead at "
                 << animals[i].age
                 << " months old." << endl;

            animals.erase(animals.begin() + i);

            if (!checkSurvival(animals))
                return false;
        }
    }

    // records the population before adding any newborns
    int originalSize = animals.size();

    // checking to see which female animals can reproduce
    for (int i = 0; i < originalSize; i++)
    {
        if (animals[i].gender == "female" &&
            animals[i].age % animals[i].breedingtimes() == 0 &&
            animals.size() < MAX_ANIMALS)
        {
            string babyGender;

            // gives newborns a random gender
            if (rand() % 2 == 0)
                babyGender = "male";
            else
                babyGender = "female";

            string babySpecies = animals[i].species;
            string babyType = animals[i].type;

            // adds a newborn animal to the ark total
            animals.push_back(
                Animal(babySpecies, babyType, babyGender, 0));
            cout << "\nA new baby " << babyGender
                 << " " << babySpecies
                 << " is born" << endl;
        }
    }

    // Checks the populatation limit (max is 50 animals)
    if (animals.size() == MAX_ANIMALS)
    {
        cout << "\nThe ark is at capacity capacity, no more babies!"
             << endl;
    }

    return checkSurvival(animals);
}

// Saves  current game progress
void saveGame(vector<Animal>& animals, int month)
{
    ofstream outFile(SAVE_FILE);

    if (!outFile)
    {
        cout << "Unable to save  game." << endl;
        return;
    }

    outFile << month << endl;
    outFile << animals.size() << endl;

    for (int i = 0; i < animals.size(); i++)
    {
        outFile << animals[i].species << " "
                << animals[i].type << " "
                << animals[i].gender << " "
                << animals[i].age << endl;
    }

    outFile.close();

    cout << "\nGame has been saved successfully" << endl;
}

// Loads a previously saved game
bool loadGame(vector<Animal>& animals, int& month)
{
    ifstream inFile(SAVE_FILE);

    if (!inFile)
    {
        cout << "\nNo saved game availible" << endl;
        return false;
    }

    int savedMonth;
    int population;

    // See whether the saved information is valid
    if (!(inFile >> savedMonth >> population) ||
        savedMonth < 0 || savedMonth > MAX_MONTHS ||
        population < 0 || population > MAX_ANIMALS)
    {
        cout << "Invalid saved file" << endl;
        return false;
    }

    vector<Animal> savedAnimals;

    string species;
    string type;
    string gender;
    int age;

    // Read the saved animal information
    for (int i = 0; i < population; i++)
    {
        if (!(inFile >> species >> type >> gender >> age))
        {
            cout << "Invalid saved file." << endl;
            return false;
        }

        savedAnimals.push_back(
            Animal(species, type, gender, age));
    }

    inFile.close();

    animals = savedAnimals;
    month = savedMonth;

    cout << "\nGame loaded successfully" << endl;

    return true;
}

int main()
{
    // Initialize  random number generator
    srand(time(0));

    vector<Animal> animals;

    int month = 0;
    int choice = 0;
    bool gameRunning = true;

    startgame(animals);

    cout << "Welcome to Noah's Ark!" << endl;
    cout << "Survive 36 months while keeping every species alive."
         << endl;

    while (gameRunning)
    {
        cout << "\nYou have been on the ark for "
             << month << " months." << endl;

        cout << "Your current population is: "
             << animals.size() << "/" << MAX_ANIMALS << endl;

        cout << "\n1 - Let another month pass" << endl;
        cout << "2 - Check inventory" << endl;
        cout << "3 - Quit" << endl;
        cout << "4 - Save game" << endl;
        cout << "5 - Load game" << endl;
        cout << "Enter your choice: ";

        // Checks for a invalid user input
        if (!(cin >> choice))
        {
            if (cin.eof())
                break;

            cin.clear();
            cin.ignore(10000, '\n');

            cout << "Please enter a valid given number." << endl;
            continue;
        }

        switch (choice)
        {
        case 1:
            if (!nextmonth(animals, month))
            {
                cout << "\nGame over, good luck next time..." << endl;
                gameRunning = false;
            }
            break;

        case 2:
            showInv(animals);
            break;

        case 3:
            cout << "\nThanks for playing" << endl;
            gameRunning = false;
            break;

        case 4:
            saveGame(animals, month);
            break;

        case 5:
            if (loadGame(animals, month))
            {
                if (!checkSurvival(animals))
                {
                    cout << "\nGame over, good luck next time..." << endl;
                    gameRunning = false;
                }
            }
            break;

        default:
            cout << "Invalid choice, please try again." << endl;
        }

        // Checks whether a player has won
        if (gameRunning && month >= MAX_MONTHS)
        {
            cout << "\nCongratulations!!" << endl;
            cout << "You've survived 36 months on Noah's Ark! Until next time..."
                 << endl;

            showInv(animals);

            gameRunning = false;
        }
    }

    return 0;
}
