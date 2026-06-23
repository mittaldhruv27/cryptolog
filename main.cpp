#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <thread>
#include <chrono>
#include <cstdlib>
#include <exception>

using namespace std;

// --- ANSI COLOR CODES ---
const string COLOR_RESET = "\033[0m";
const string COLOR_GREEN = "\033[32m";
const string COLOR_RED = "\033[31m";
const string COLOR_CYAN = "\033[36m";
const string COLOR_YELLOW = "\033[33m";

// =====================================================================
// ZONE 1: PRIYANSHI
// Watchdog Thread, System Clock, Checksums, Exceptions
// =====================================================================

class TamperException : public exception {
public:
    const char* what() const noexcept override {
        return "[!] ALERT: TAMPER DETECTION TRIGGERED! The encrypted file has been maliciously altered. Skipping entry.";
    }
};

class SecurityUtils {
public:
    static string getCurrentTime() {
        time_t now = time(nullptr);
        char buffer[100];
        strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", localtime(&now));
        
        string timeString = string(buffer);
        return timeString;
    }

    static string createSimpleChecksum(const string& data) {
        long long sum = 0;
        
        for (char c : data) {
            sum = sum + c;
        }
        
        string sumAsString = to_string(sum);
        return sumAsString;
    }
};

class WatchdogTimer {
private:
    time_t lastActionTime;
    const double MAX_IDLE_SECONDS = 300.0;

public:
    WatchdogTimer() {
        updateActivityTime();
    }

    void updateActivityTime() {
        lastActionTime = time(nullptr);
    }

    void start(void (*alertCallback)(const string&, const string&, bool)) {
        updateActivityTime();
        
        thread([this, alertCallback]() {
            while (true) {
                this_thread::sleep_for(chrono::seconds(1));
                
                time_t currentTime = time(nullptr);
                double secondsIdle = difftime(currentTime, lastActionTime);
                
                bool isIdleTooLong = (secondsIdle >= MAX_IDLE_SECONDS);
                
                if (isIdleTooLong) {
                    cout << endl << endl;
                    alertCallback("[!] MAX IDLE TIME REACHED. VAULT AUTO-LOCKED.", COLOR_RED, true);
                    exit(0);
                }
            }
        }).detach();
    }
};

// =====================================================================
// ZONE 2: RIDDHI
// Abstract Engine and Enigma Math
// =====================================================================

class CryptoEngine {
protected:
    unsigned long seed;

public:
    CryptoEngine(unsigned long inputSeed) {
        seed = inputSeed;
    }
    
    virtual ~CryptoEngine() {
        // Virtual destructor for memory safety
    }
    
    virtual string encrypt(const string& text) = 0;
    virtual string decrypt(const string& text) = 0;
};

class EnigmaCipher : public CryptoEngine {
private:
    const string ALPHABET = " !\"#$%&'()*+,-./0123456789:;<=>?@ABCDEFGHIJKLMNOPQRSTUVWXYZ[\\]^_`abcdefghijklmnopqrstuvwxyz{|}~";
    const string ROTOR =    "zxcvbnm,./asdfghjkl;'qwertyuiop[]\\1234567890-=ZXCVBNM<>?ASDFGHJKL:\"QWERTYUIOP{}|!@#$%^&*()_+~` ";
    const int ALPHABET_SIZE = 95;

public:
    EnigmaCipher(unsigned long inputSeed) : CryptoEngine(inputSeed) { }

    string encrypt(const string& input) override {
        string finalOutput = "";
        int currentRotorPosition = seed % ALPHABET_SIZE;
        
        for(char currentChar : input) {
            size_t alphabetIndex = ALPHABET.find(currentChar);
            
            if(alphabetIndex == string::npos) {
                finalOutput = finalOutput + currentChar;
                continue;
            }
            
            // Step 1: Shift and Scramble
            int shiftedIndex = alphabetIndex + currentRotorPosition;
            int wrappedShiftedIndex = shiftedIndex % ALPHABET_SIZE;
            char scrambledChar = ROTOR[wrappedShiftedIndex];
            
            // Step 2: Unshift and map back
            int outputIndex = ALPHABET.find(scrambledChar);
            int unshiftedIndex = outputIndex - currentRotorPosition;
            int safePositiveIndex = unshiftedIndex + ALPHABET_SIZE;
            int finalIndex = safePositiveIndex % ALPHABET_SIZE;
            
            finalOutput = finalOutput + ALPHABET[finalIndex];
            
            // Spin Rotor
            currentRotorPosition = currentRotorPosition + 1;
            currentRotorPosition = currentRotorPosition % ALPHABET_SIZE;
        }
        
        return finalOutput;
    }

    string decrypt(const string& input) override {
        string finalOutput = "";
        int currentRotorPosition = seed % ALPHABET_SIZE;
        
        for(char currentChar : input) {
            size_t alphabetIndex = ALPHABET.find(currentChar);
            
            if(alphabetIndex == string::npos) {
                finalOutput = finalOutput + currentChar;
                continue;
            }
            
            // Step 1: Shift and locate in scrambled rotor
            int shiftedIndex = alphabetIndex + currentRotorPosition;
            int wrappedShiftedIndex = shiftedIndex % ALPHABET_SIZE;
            char targetChar = ALPHABET[wrappedShiftedIndex];
            
            // Step 2: Unshift to find original mapped character
            int mappedIndex = ROTOR.find(targetChar);
            int unshiftedIndex = mappedIndex - currentRotorPosition;
            int safePositiveIndex = unshiftedIndex + ALPHABET_SIZE;
            int finalIndex = safePositiveIndex % ALPHABET_SIZE;
            
            finalOutput = finalOutput + ALPHABET[finalIndex];
            
            // Spin Rotor
            currentRotorPosition = currentRotorPosition + 1;
            currentRotorPosition = currentRotorPosition % ALPHABET_SIZE;
        }
        
        return finalOutput;
    }
};

// =====================================================================
// ZONE 3: DHRUV
// Global Terminal UI
// =====================================================================

void printMessage(const string& text, const string& color = "", bool newline = true) {
    if (!color.empty()) {
        cout << color;
    }
    
    cout << text;
    
    if (!color.empty()) {
        cout << COLOR_RESET;
    }
    
    if (newline) {
        cout << endl;
    }
}

// =====================================================================
// ZONE 4: SHOURYA
// Hard Drive I/O, Tamper Detection Logic
// =====================================================================

class VaultManager {
public:
    void saveEntry(const string& activeFile, const string& encryptedText, const string& checksum, const string& delimiter) {
        ofstream file(activeFile, ios::app);
        
        if (file.is_open()) {
            file << encryptedText << delimiter << checksum << endl;
            file.close();
            
            cout << endl;
            printMessage(">> Entry encrypted and locked securely.", COLOR_GREEN);
        } else {
            cout << endl;
            printMessage(">> Error opening vault file.", COLOR_RED);
        }
    }

    void readVault(const string& activeFile, CryptoEngine* activeCipher, const string& delimiter) {
        ifstream file(activeFile);
        
        if (!file.is_open()) {
            cout << endl;
            printMessage(">> Vault is empty or does not exist.", COLOR_YELLOW);
            return;
        }

        cout << endl;
        printMessage("=== DECRYPTING VAULT ===", COLOR_GREEN);
        cout << endl;
        
        string currentLine = "";
        string encryptedBlock = "";
        int entryNumber = 1;

        while (getline(file, currentLine)) {
            
            if (currentLine.find(delimiter) == 0) {
                // Extract Saved Checksum
                string savedChecksum = currentLine.substr(delimiter.length());
                savedChecksum.erase(savedChecksum.find_last_not_of(" \n\r\t") + 1);
                
                // Recalculate using Person 2's utility
                string calculatedChecksum = SecurityUtils::createSimpleChecksum(encryptedBlock);

                try {
                    if (calculatedChecksum != savedChecksum) {
                        throw TamperException();
                    }
                    
                    // Decrypt using Person 1's engine
                    string plainText = activeCipher->decrypt(encryptedBlock);
                    printMessage(plainText, COLOR_GREEN, false);
                    printMessage("------------------------", COLOR_CYAN);

                } catch (const TamperException& e) {
                    cout << endl;
                    printMessage(e.what(), COLOR_RED);
                }

                encryptedBlock = "";
                entryNumber = entryNumber + 1;
                
            } else {
                encryptedBlock = encryptedBlock + currentLine + "\n";
            }
        }
        
        file.close();
    }
};

// =====================================================================
// ZONE 5: DHRUV
// The Lockbox Controller & Main Loop
// =====================================================================

class Lockbox {
private:
    const string REAL_PIN = "1234";
    const string DURESS_PIN = "9999";
    const string REAL_FILE = "/Users/dhruv/Desktop/Codes/C++/CryptoLog/CryptoLog/journal.txt";
    const string DURESS_FILE = "/Users/dhruv/Desktop/Codes/C++/CryptoLog/CryptoLog/decoy.txt";
    const string DELIMITER = "|||CHECKSUM:";

    string activeFile;
    
    CryptoEngine* activeCipher;
    WatchdogTimer securityTimer;
    VaultManager vaultManager;

public:
    Lockbox() {
        activeCipher = nullptr;
    }

    ~Lockbox() {
        if (activeCipher != nullptr) {
            delete activeCipher;
        }
    }

    //Login authentication logic
    bool login(const string& pin) {
        if (pin == REAL_PIN) {
            activeFile = REAL_FILE;
        } else if (pin == DURESS_PIN) {
            activeFile = DURESS_FILE;
        } else {
            return false;
        }

        string checksumFromPin = SecurityUtils::createSimpleChecksum(pin);
        unsigned long cipherSeed = stoul(checksumFromPin);
        
        activeCipher = new EnigmaCipher(cipherSeed);
        
        securityTimer.start(printMessage);
        
        return true;
    }

    //New Entry Writing
    void writeNewEntry() {
        cout << endl;
        printMessage("--- New Entry ---", COLOR_CYAN);
        printMessage("Type your thoughts. Type 'END' on a new line to save and exit.", COLOR_CYAN);
        cout << endl;
        
        string fullEntry = "";
        string currentLine = "";
        
        cin.clear();
        cin.ignore(10000, '\n');
        
        while (getline(cin, currentLine)) {
            securityTimer.updateActivityTime();
            
            if (currentLine == "END") {
                break;
            }
            
            fullEntry = fullEntry + currentLine + "\n";
        }

        string currentTimeString = SecurityUtils::getCurrentTime();
        string entryWithTime = "[" + currentTimeString + "]\n" + fullEntry;
        
        string encryptedText = activeCipher->encrypt(entryWithTime);
        string checksum = SecurityUtils::createSimpleChecksum(encryptedText);

        vaultManager.saveEntry(activeFile, encryptedText, checksum, DELIMITER);
    }

    //Accessing Past Entries
    void readPastEntries() {
        securityTimer.updateActivityTime();
        
        vaultManager.readVault(activeFile, activeCipher, DELIMITER);
    }

    //Menu Function
    void runMenu() {
        int menuChoice = 0;
        
        while (true) {
            securityTimer.updateActivityTime();
            
            cout << endl;
            printMessage("1. Read Entries\n2. Write New Entry\n3. Lock Vault & Exit\n> ", COLOR_CYAN, false);
            
            cin >> menuChoice;
            securityTimer.updateActivityTime();

            if(cin.fail()) {
                cin.clear();
                cin.ignore(10000, '\n');
                printMessage("Invalid input. Please type a number.", COLOR_YELLOW);
                continue;
            }

            if (menuChoice == 1) {
                readPastEntries();
            } else if (menuChoice == 2) {
                writeNewEntry();
            } else if (menuChoice == 3) {
                printMessage("Vault Locked. Goodbye.", COLOR_CYAN);
                break;
            } else {
                printMessage("Invalid option. Please type 1, 2, or 3.", COLOR_YELLOW);
            }
        }
    }
};

int main() {
    Lockbox myJournal;
    string pin = "";
    
    cout << COLOR_CYAN << "Enter Vault PIN: " << COLOR_RESET;
    cin >> pin;

    bool isAccessGranted = myJournal.login(pin);

    if (isAccessGranted) {
        cout << COLOR_GREEN << "Access Granted. Welcome back." << COLOR_RESET << endl;
        myJournal.runMenu();
    } else {
        cout << COLOR_RED << "Access Denied. Security logging initiated." << COLOR_RESET << endl;
    }

    return 0;
}
