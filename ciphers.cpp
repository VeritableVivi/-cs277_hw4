
#include <cctype>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "include/caesar_dec.h"
#include "include/caesar_enc.h"
#include "include/subst_dec.h"
#include "include/subst_enc.h"
#include "utils.h"

using namespace std;

// Initialize random number generator in .cpp file for ODR reasons
std::mt19937 Random::rng;

const string ALPHABET = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";

// Function declarations go at the top of the file so we can call them
// anywhere in our program, such as in main or in other functions.
// Most other function declarations are in the included header
// files.

// When you add a new helper function, make sure to declare it up here!

/**
 * Print instructions for using the program.
 */
void printMenu();
void scoreText(const QuadgramScorer& scorer);
void decryptSubstCipherFromFile(const QuadgramScorer& scorer);

int main() {
  Random::seed(time(NULL));
  string command;

  cout << "Welcome to Ciphers!" << endl;
  cout << "-------------------" << endl;
  cout << endl;

  // opening dictionary text and adding it to dictionary vector
  vector<string> dictionary;
  ifstream file("dictionary.txt");
  string word;
  while (file >> word) {
    string cleanedWord = clean(word);
    if (!cleanedWord.empty()) {
      dictionary.push_back(cleanedWord);
    }
  }

  // Parse the file and create the QuadgramScorer
  vector<string> quadgrams;
  vector<int> counts;
  ifstream file1("english_quadgrams.txt");
  string line;
  while (getline(file1, line)) {
    stringstream ss(line);
    string quadgram;
    string countStr;

    // Split the line by the comma
    getline(ss, quadgram, ',');
    getline(ss, countStr, ',');

    // Store the quadgram
    quadgrams.push_back(quadgram);

    // Convert the count to integer and store it
    counts.push_back(stoi(countStr));
  }

  QuadgramScorer scorer(quadgrams, counts);

  do {
    printMenu();
    cout << endl << "Enter a command (case does not matter): ";

    // Use getline for all user input to avoid needing to handle
    getline(cin, command);
    cout << endl;
    if (command == "a" || command == "A") {
      applyRandSubstCipherCommand();
    }
    if (command == "c" || command == "C") {
      caesarEncryptCommand();
    }
    if (command == "d" || command == "D") {
      caesarDecryptCommand(dictionary);
    }
    if (command == "e" || command == "E") {
      computeEnglishnessCommand(scorer);
    }
    if (command == "s" || command == "S") {
      decryptSubstCipherCommand(scorer);
    }
    if (command == "f" || command == "F") {
      decryptSubstCipherFromFile(scorer);
    }
    if (command == "R" || command == "r") {
      string seed_str;
      cout << "Enter a non-negative integer to seed the random number "
              "generator: ";
      getline(cin, seed_str);
      Random::seed(stoi(seed_str));
    }

    cout << endl;
  } while (!(command == "x" || command == "X") && !cin.eof());

  return 0;
}

void printMenu() {
  cout << "Ciphers Menu" << endl;
  cout << "------------" << endl;
  cout << "C - Encrypt with Caesar Cipher" << endl;
  cout << "D - Decrypt Caesar Cipher" << endl;
  cout << "E - Compute English-ness Score" << endl;
  cout << "A - Apply Random Substitution Cipher" << endl;
  cout << "S - Decrypt Substitution Cipher from Console" << endl;
  cout << "F - Decrypt Substitution Cipher from File" << endl;
  cout << "R - Set Random Seed for Testing" << endl;
  cout << "X - Exit Program" << endl;
}

// "#pragma region" and "#pragma endregion" group related functions in this file
// to tell VSCode that these are "foldable". You might have noticed the little
// down arrow next to functions or loops, and that you can click it to collapse
// those bodies. This lets us do the same thing for arbitrary chunks!
#pragma region CaesarEnc

char rot(char c, int amount) {
  // First convert to uppercase since ALPHABET is all uppercase
  c = toupper(c);

  int index = ALPHABET.find(c);
  if (index == string::npos) {
    return c;  // Return original character if not found in alphabet
               // (non-alphabetical characters)
  }
  index = (index + amount) % 26;  // adds rotation amount and wrap around logic
  char letter = ALPHABET[index];
  return letter;
}

string rot(const string& line, int amount) {
  string result;
  for (char c : line) {
    if (isalpha(c)) {  // check character is a letter
      c = toupper(c);  // converts to upper case

      result += rot(c, amount);  // rotates and adds letter to result
    } else if (isspace(c)) {
      result += c;  // if it is a space, just add it how it is.
    }
  }
  return result;
}

void caesarEncryptCommand() {
  string text;  // Stores the user input text
  string shiftAmountStr;
  int shiftAmount;       // Stores the shift amount as an integer
  string encryptedText;  // the resulting encrypted text

  cout << "Enter the text to encrypt: ";
  getline(cin, text);

  cout << "Enter the amount to rotate by: ";
  getline(cin, shiftAmountStr);

  shiftAmount =
      stoi(shiftAmountStr);  // Convert the shift amount from string to integer

  encryptedText = rot(
      text,
      shiftAmount);  // Encrypt the text using the Caesar cipher shift function

  cout << "Encrypted text: " << encryptedText << endl;
}

#pragma endregion CaesarEnc

#pragma region CaesarDec

void rot(vector<string>& strings, int amount) {
  for (string& str : strings) {
    str = rot(str,
              amount);  // Apply the Caesar cipher shift to the current string
  }
}

string clean(const string& s) {
  string cleaned =
      "";  // Initialize an empty string to store the cleaned result
  for (char c : s) {
    // Check if the character is a letter
    if (isalpha(c)) {
      cleaned +=
          toupper(c);  // Convert to uppercase and add to the cleaned string
    }
  }
  return cleaned;  // Return the cleaned string
}

vector<string> splitBySpaces(const string& s) {
  vector<string> result;  // Vector to store extracted words
  string word;            // Temporary string to hold each word
  bool inWord = false;
  // Iterate through each character in input string
  for (char c : s) {
    // If the current character is a space
    if (isspace(c)) {
      if (inWord) {
        if (!word.empty()) {
          result.push_back(word);  // Store the completed word
        }
        word.clear();    // Reset word storage
        inWord = false;  // no longer inside a word
      }
    } else {  // If the character is not a space
      inWord = true;
      if (isalpha(c)) {
        word += toupper(c);  // Convert to uppercase and add to word
      }
    }
  }

  // add last word if there is one
  if (!word.empty()) {
    result.push_back(word);
  }

  return result;  // Return the vector of words
}

string joinWithSpaces(const vector<string>& words) {
  // Return empty string if no words
  if (words.empty()) return "";

  string result = words[0];  // start with first word

  for (size_t i = 1; i < words.size(); ++i) {
    result += " " + words[i];  // adding space between words
  }

  return result;
}

int numWordsIn(const vector<string>& words, const vector<string>& dict) {
  int count = 0;  // number of matching words
  // Iterate over each word in the input list
  for (const string& word : words) {
    // Check if the word exists in the dictionary
    for (const string& dictWord : dict) {
      if (word == dictWord) {  // If a match is found
        count++;
        break;
      }
    }
  }
  return count;  // Return the total count of matching words
}

void caesarDecryptCommand(const vector<string>& dict) {
  string cipherText;

  cout << "Enter the text to decrypt: ";
  getline(cin, cipherText);

  // Split the input text into words
  vector<string> words = splitBySpaces(cipherText);
  if (words.empty()) {
    cout << "No good decryptions found" << endl;
    return;
  }

  int totalWords = words.size();
  bool foundAny = false;

  // all possible shifts
  for (int shift = 0; shift < 26; ++shift) {
    vector<string> rotatedWords = words;  // rotate copy of the words
    rot(rotatedWords, shift);

    // Count how many rotated words are in the dictionary
    int matchCount = numWordsIn(rotatedWords, dict);

    // If more than half the words match
    if (matchCount * 2 > totalWords) {
      foundAny = true;

      string result;
      for (size_t i = 0; i < words.size(); i++) {
        // Rotate each character in the word
        for (char c : words[i]) {
          if (isalpha(c)) {
            result += rot(c, shift);
          }
        }
        // Add a single space after each word except the last
        if (i < words.size() - 1) {
          result += " ";
        }
      }
      cout << result << endl;
    }
  }

  if (!foundAny) {
    cout << "No good decryptions found" << endl;
  }
}

#pragma endregion CaesarDec

#pragma region SubstEnc

string applySubstCipher(const vector<char>& cipher, const string& s) {
  string result;
  for (char c : s) {
    if (isalpha(c)) {
      int index;
      if (isupper(c)) {
        index = c - 'A';  // uppercase adjustment
      } else {
        index = c - 'a';  // lowercase
      }
      result += cipher[index];  // applies substitution
    } else {
      result += c;  // Non-letter characters are added unchanged
    }
  }
  return result;
}

void applyRandSubstCipherCommand() {
  string text;
  cout << "Enter the text to encrypt: ";
  getline(cin, text);

  vector<char> cipher =
      genRandomSubstCipher();  // call funciton to get random cipher
  string cipherText = applySubstCipher(cipher, text);

  cout << "Encrypted text: " << cipherText << endl;
}

#pragma endregion SubstEnc

#pragma region SubstDec

double scoreString(const QuadgramScorer& scorer, const string& s) {
  double totalScore = 0.0;
  string cleanText = clean(s);  // Clean the text first to remove non-letters

  // if there is at least one quadgram
  if (cleanText.length() >= 4) {
    for (size_t i = 0; i <= cleanText.length() - 4; ++i) {
      string quadgram = cleanText.substr(i, 4);
      totalScore += scorer.getScore(quadgram);
    }
  }

  return totalScore;
}

void computeEnglishnessCommand(const QuadgramScorer& scorer) {
  string inputText;
  cout << "Enter the text to analyze: ";
  getline(cin, inputText);

  string cleanedText = clean(inputText);
  double englishnessScore =
      scoreString(scorer, cleanedText);  // Compute the Englishness score using
                                         // the provided QuadgramScorer
  cout << "Englishness score: " << englishnessScore << endl;
  return;
}
vector<char> decryptSubstCipher(const QuadgramScorer& scorer,
                                const string& ciphertext) {
  vector<char> bestCipher;
  double bestScore = -1000000.0;  // starting really low
  // Try multiple random starting points
  for (int attempt = 0; attempt < 25; attempt++) {
    vector<char> currentCipher = genRandomSubstCipher();
    string decrypted = applySubstCipher(currentCipher, ciphertext);
    double currentScore = scoreString(scorer, decrypted);

    // Hill climbing
    bool improved;
    do {
      improved = false;

      // Try swapping each pair of letters
      for (size_t i = 0; i < currentCipher.size(); i++) {
        for (size_t j = i + 1; j < currentCipher.size(); j++) {
          // swapping
          swap(currentCipher[i], currentCipher[j]);
          decrypted = applySubstCipher(currentCipher, ciphertext);
          double newScore = scoreString(scorer, decrypted);

          if (newScore > currentScore) {
            // Keep the improvement
            currentScore = newScore;
            improved = true;
          } else {
            // Undo the swap
            swap(currentCipher[i], currentCipher[j]);
          }
        }
      }
    } while (improved);
    // check if best solution is better than current
    if (currentScore > bestScore) {
      bestScore = currentScore;
      bestCipher = currentCipher;
    }
  }
  return bestCipher;
}

void decryptSubstCipherCommand(const QuadgramScorer& scorer) {
  string ciphertext;
  cout << "Enter the text to decrypt: ";
  getline(cin, ciphertext);
  vector<char> cipher =
      decryptSubstCipher(scorer, ciphertext);  // decryption cipher

  // Apply the cipher to decrypt the text
  string decrypted = applySubstCipher(cipher, ciphertext);

  // Output the decrypted text
  cout << decrypted << endl;
}

void decryptSubstCipherFromFile(const QuadgramScorer& scorer) {
  string inputFile;
  string outputFile;

  cout << "Enter input filename: ";
  getline(cin, inputFile);

  cout << "Enter output filename: ";
  getline(cin, outputFile);

  // Read input file
  ifstream inFile(inputFile);
  if (!inFile) {
    return;
  }

  // Read entire file content
  stringstream buffer;
  buffer << inFile.rdbuf();
  string ciphertext = buffer.str();
  inFile.close();

  // Get the decryption cipher
  vector<char> cipher = decryptSubstCipher(scorer, ciphertext);

  // Apply the cipher to decrypt the text
  string decrypted = applySubstCipher(cipher, ciphertext);

  // Write to output file
  ofstream outFile(outputFile);
  if (!outFile) {
    return;
  }
  outFile << decrypted;

  cout << "Decryption done: " << outputFile << endl;
}

void scoreText(const QuadgramScorer& scorer) {
  string text;

  cout << "Enter text to score: ";
  getline(cin, text);

  // Remove non-letters and convert to uppercase
  string cleaned;
  for (char c : text) {
    if (isalpha(c)) {
      cleaned += toupper(c);
    }
  }

  // Use the existing scoreString function which properly handles the quadgram
  // scoring
  double score = scoreString(scorer, cleaned);
  cout << "Score: " << score << endl;
}

#pragma endregion SubstDec