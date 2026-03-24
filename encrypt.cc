#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;
void buildAlphaArray (char myArray[]);
void buildNumArray (int numArray[]);
void printArray(char myArray[], int mySize);
void printNumArray(int numArray[], int usrSize);
void rotateArrayRight( char toArray[], int toSize);
void rotateArrayLeft( char toArray[], int toSize);
void readTextToString(string& encryptText);
void encryptText(string encryptText, char regArray[], int numArray[], char cyphAlphArray[], char cyphNumArray[], int size, int numSize);
int main()
{
   int size = 26;
   int numSize = 10;
   int numberArray [numSize];
   char plainArray [size];
   char cypherAlphArray [size];
   char cypherNumArray [numSize];
   int inputOption;
   string encryptionText;
   
    cout << "Select an option: " << endl;
    cout << "1: Encrypt | 2: Decrypt ";

    cin >> inputOption;

    if (inputOption == 1) {
        // ask for file
        // read file contents into fstream

        readTextToString(encryptionText);

        // create a plain text array and number array

        buildAlphaArray(plainArray);
        buildNumArray(numberArray);

        // create alphanumeric cypher array

        rotateArrayRight(cypherAlphArray, size);
        rotateArrayRight(cypherNumArray, numSize);

        // read the fstream and change contents to match cypher array

        encryptText(encryptionText, plainArray, numberArray, cypherAlphArray, cypherNumArray, size, numSize);

        // print results
    }


   // Build my plain text array
    //buildAlphaArray(plainArray);
    //printArray(plainArray, size);

    // Build my number text array
    //buildNumArray(numberArray);
    //printNumArray(numberArray, numSize);

   // Build my cypher text array
    //buildAlphaArray(cypherArray);
    //printArray(cypherArray, size);

   // Test shifting cyber array to the right
   //rotateArrayRight(cypherArray,size);
   //printArray(cypherArray, size);

   // Test shifting cyber array to the left
   //rotateArrayLeft(cypherArray,size);
   //printArray(cypherArray, size);
}

//////////////////////////////////////////////////
// Function encryptText
// Input:  Encrypts text and saves to a new file. 
// Returns: File including encrypted text.
/////////////////////////////////////////////////

void encryptText(string encryptText, char regArray[], int numArray[], char cyphAlphArray[], char cyphNumArray[], int size, int numSize) {
    int i;
    int stringLetter = 0;
    ofstream encryptedFile;
    string newFileName;
    string newString = ".";
    bool foundMatch = false;

    cout << "Enter name of file you'd like to write your encrypted text to: ";
    cin >> newFileName;

    encryptedFile.open(newFileName);

    for (i = 0; i < encryptText.size(); i++) {
        stringLetter = 0;
        while(foundMatch != true) {
            if (encryptText.at(i) == regArray[stringLetter]) {
                newString += cyphAlphArray[stringLetter];
                foundMatch = true;
                cout << newString << endl;
            }
            else if (encryptText.at(i) == numArray[stringLetter]) {
                newString += cyphNumArray[stringLetter];
                foundMatch = true;
                cout << newString << endl;
            }
            else if (stringLetter == 27) {
                newString += encryptText.at(i);
                cout << newString << endl;
            }
            stringLetter++;
        }
        foundMatch = false;
    }

    cout << newString;

    encryptedFile << newString;
    encryptedFile.close();

}

//////////////////////////////////////////////////
// Function readTextToString
// Input:  Takes file intended to be encyrpted/decrypted.
// Returns: String containing contents from given
//          text file. 
//  
/////////////////////////////////////////////////
void readTextToString(string& encryptText) {
    ifstream encryptionFS;
    string fileName;

    cout << "Enter file name: ";
    cin >> fileName;
    encryptionFS.open(fileName);

    if (!encryptionFS.is_open()) {
        cout << "Could not open file." << endl;        
    }

    getline(encryptionFS, encryptText);

    cout << encryptText << endl;

    return;

}

//////////////////////////////////////////////////
// Function BuildNumArray
// Input:  Takes an address to an array
// Returns: The array addressed by parameter is filled with 
//          sigle digit numbers.  Array size must be 10
//  fill the array with numbers 0-9 and return
/////////////////////////////////////////////////
void buildNumArray (int numArray[])
{
    // Taking advantage of the ascii codes,
    // increment the letter by one, to get the next
    // letter
    int currentNum = 0;
    for (int i=0; i<10; i++)
    {
        numArray[i]=currentNum;
        currentNum++;            
    }
    return;
}

//////////////////////////////////////////////////
// Function BuildPlainArray
// Input:  Takes an address to an array
// Returns: The array addressed by parameter is filled with 
//          alphabetic characters.  Array size must be 26
//  fill the array with alphabet and return
/////////////////////////////////////////////////
void buildAlphaArray (char myArray[])
{
    // Taking advantage of the ascii codes,
    // increment the letter by one, to get the next
    // letter
    char letter = 'a';
    for (int i=0; i<26; i++)
    {
        myArray[i]=letter;
        letter++;            
    }
    return;
}

/////////////////////////////////////////////////
// Print array
// Input:  The address of the array 
//         the size of the array
// Returns:  Nothing
// Function:  prints the array to the screen
/////////////////////////////////////////////////
void printArray(char myArray[], int mySize)
{
    for (int i=0; i<mySize; i++ )
      {
        cout << myArray[i] << " ";
      }
    cout << endl;
    return;
}

/////////////////////////////////////////////////
// Print array
// Input:  The address of the array 
//         the size of the array
// Returns:  Nothing
// Function:  prints the array to the screen
/////////////////////////////////////////////////
void printNumArray(int myArray[], int mySize)
{
    for (int i=0; i<mySize; i++ )
      {
        cout << myArray[i] << " ";
      }
    cout << endl;
    return;
}

/////////////////////////////////////////////////
// rotateArrayRight
// Input:  the address of the array
//         the size of the array
// Returns:  the array addressed by the input is
//           changed such that each element is moved
//           to the position of the element to its right. 
/////////////////////////////////////////////////
void rotateArrayRight(char arr[], int mySize) 
{ 
	char temp = arr[mySize-1]; 
	for (int i= mySize-2; i >=0; i--) 
		arr[i+1] = arr[i ]; 

	arr[0] = temp; 
    return;
} 

/////////////////////////////////////////////////
// rotateArrayLeft
// Input:  the address of the array
//         the size of the array
// Returns:  the array addressed by the input is
//           changed such that each element is moved
//           to the position of the element to its left. 
/////////////////////////////////////////////////
void rotateArrayLeft(char arr[], int mySize) 
{ 
	char temp = arr[0]; 
	for (int i=0; i< mySize-1; i++) 
		arr[i] = arr[i+1];  
	arr[mySize-1] = temp; 
    return;
} 
