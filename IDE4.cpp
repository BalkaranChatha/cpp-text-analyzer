// Balkaran Chatha
// 5/20/24
// Text Analyzer IDE #4
//This program reads text from files, counts and sorts unique words,
//and provides statistics such as total words, unique words, count of short words,
//and the longest word found.


#include <iostream>
#include <iomanip>
#include <string>
#include <cctype>
#include <fstream>
using namespace std;

const int LISTSIZE = 200; // max number of unique words in sentence

struct wordStruct {
    string word; // Stores unique words found in the text
    int wordLength; // Length of the word
    int wordCount; // How many of the words in the text
};

const string FILE_TO_TEST = "OneLine.txt"; // File to analyze (change as needed)
//const string FILE_TO_TEST = "TESTFILE.txt"; // File to analyze (change as needed)
//const string FILE_TO_TEST = "FrostPoemInput.txt"; // File to analyze (change as needed)


void findWords(string line, wordStruct words[], int &totalCount, int &uniqueCount);
void convertWordToLowerCase(string &word);
void storeWords(wordStruct words[LISTSIZE], string keyWord, int &uniqueCount);
void SortList(wordStruct words[LISTSIZE], int uniqueCount);
string findLongestWord(wordStruct words[LISTSIZE], int uniqueCount);
int countShortWords(wordStruct words[LISTSIZE], int uniqueCount);
void outputStats(int uniqueCount, int totalCount, int shortWordCount, string longestWord);
void outputStats(ofstream &fout, int uniqueCount, int totalCount, int shortWordCount, string longestWord);
void outputWordList(wordStruct words[LISTSIZE], int uniqueCount);
void outputWordList(ofstream &fout, wordStruct words[LISTSIZE], int uniqueCount);

int main() {
    ifstream fin;
    ofstream fout("Output.txt");
    fin.open(FILE_TO_TEST);
    if (!fin.is_open()) {
        cout << "Error opening input file ";
        return 1;
    }

    string line; // Stores each line of text read from the file
    wordStruct words[LISTSIZE]; // Array to store unique words and their information

    int totalCount = 0; // Total word count
    int uniqueCount = 0; // Number of unique words
    int shortWordCount = 0; // Count of short words (3 characters or less)
    string longWord = "";

    while (!fin.eof()) {
        getline(fin, line);
        cout << line << endl;
        fout << line << endl; // Echo the line that was read into the output file
        if (line.length() > 1) // Ignore empty lines
            findWords(line, words, totalCount, uniqueCount); // Process each line to find and store words
    }

    SortList(words, uniqueCount);
    shortWordCount = countShortWords(words, uniqueCount);
    longWord = findLongestWord(words, uniqueCount);

    outputWordList(words, uniqueCount); // Output the list of unique words and their counts
    outputWordList(fout, words, uniqueCount); // Also output to the file
    outputStats(uniqueCount, totalCount, shortWordCount, longWord); // Output statistics to the console
    outputStats(fout, uniqueCount, totalCount, shortWordCount, longWord); // Also output statistics to the file

    fin.close();
    fout.close();

    return 0;
}

void findWords(string line, wordStruct words[], int &totalCount, int &uniqueCount) {
    string nextWord;
    unsigned j = 0;
    unsigned k = 0;

    while (k < line.length() && !isalpha(line.at(k))) {
        k++; j++;
    }

    while (k < line.length()) {
        if (isalpha(line.at(k))) {
            k++;
        } else {
            nextWord = line.substr(j, k - j);
            totalCount++;
            j = k;
            convertWordToLowerCase(nextWord);
            storeWords(words, nextWord, uniqueCount);

            while (j < line.length() && !isalpha(line.at(j))) {
                j++;
            }
            k = j;
        }
    }
}

void storeWords(wordStruct words[LISTSIZE], string keyWord, int &uniqueCount) {
    // Check if the word already exists in the array of unique words
    for (int j = 0; j < uniqueCount; j++) {
        if (keyWord == words[j].word) {
            words[j].wordCount++; // Increment the count if the word is already present
            return;
        }
    }

    // If the word is not found, add it as a new unique word
    words[uniqueCount].word = keyWord;
    words[uniqueCount].wordLength = keyWord.length();
    words[uniqueCount].wordCount = 1;
    uniqueCount++;
}

void convertWordToLowerCase(string &word) {
    // Convert the given word to lowercase
    for (char &c : word) {
        c = tolower(c);
    }
}

int countShortWords(wordStruct words[LISTSIZE], int uniqueCount) {
    int shortWordCount = 0;
    // Count words with length 3 or less
    for (int i = 0; i < uniqueCount; i++) {
        if (words[i].wordLength <= 3) {
            shortWordCount++;
        }
    }
    return shortWordCount;
}

string findLongestWord(wordStruct words[LISTSIZE], int uniqueCount) {
    string longestWord = words[0].word;
    // Find the longest word in the list
    for (int i = 1; i < uniqueCount; i++) {
        if (words[i].wordLength > longestWord.length()) {
            longestWord = words[i].word;
        }
    }
    return longestWord;
}

void SortList(wordStruct words[LISTSIZE], int uniqueCount) {
    // Sort the list of words alphabetically
    for (int i = 0; i < uniqueCount - 1; i++) {
        int minIndex = i;
        for (int j = i + 1; j < uniqueCount; j++) {
            if (words[j].word < words[minIndex].word) {
                minIndex = j;
            }
        }
        swap(words[i], words[minIndex]);
    }
}

void outputWordList(wordStruct words[LISTSIZE], int uniqueCount) {
    // Output the list of words, their counts, and lengths to the console
    cout << setw(15) << left << "Words" << setw(10) << "How Many " << setw(10) << "Word Length" << endl;
    cout << "-------------------------------------" << endl;
    for (int i = 0; i < uniqueCount; i++) {
        cout << setw(15) << left << words[i].word << setw(10) << words[i].wordCount << setw(10) << words[i].wordLength << endl;
    }
}

void outputWordList(ofstream &fout, wordStruct words[LISTSIZE], int uniqueCount) {
    // Output the list of words, their counts, and lengths to the output file
    fout << setw(15) << left << "Words" << setw(10) << "How Many  " << setw(10) << "Word Length" << endl;
    fout << "-------------------------------------" << endl;
    for (int i = 0; i < uniqueCount; i++) {
        fout << setw(15) << left << words[i].word << setw(10) << words[i].wordCount << setw(10) << words[i].wordLength << endl;
    }
}

void outputStats(int uniqueCount, int totalCount, int shortWordCount, string longestWord) {
    // Output overall statistics to the console
    cout << "Total number of words: " << totalCount << endl;
    cout << "Number of unique words: " << uniqueCount << endl;
    cout << "Number of short words: " << shortWordCount << endl;
    cout << "Longest word: " << longestWord << endl;
}

void outputStats(ofstream &fout, int uniqueCount, int totalCount, int shortWordCount, string longestWord) {
    // Output overall statistics to the output file
    fout << "Total number of words: " << totalCount << endl;
    fout << "Number of unique words: " << uniqueCount << endl;
    fout << "Number of short words: " << shortWordCount << endl;
    fout << "Longest word: " << longestWord << endl;
}
