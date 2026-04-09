#include <iostream>
#include <string>
#include <limits>
#include <ctime>

using namespace std;

class CaesarCipher {
private:
	int shiftValue;

protected:
	string encode(const string& message) const {
		string result = message;

		for (int i = 0; i < result.length(); i++) {
			char ch = result[i];

			if (ch >= 'a' && ch <= 'z') {
				result[i] = char(((ch - 'a' + shiftValue) % 26) + 'a');
			}
			else if (ch >= 'A' && ch <= 'Z') {
				result[i] = char(((ch - 'A' + shiftValue) % 26) + 'A');
			}
		}

		return result;
	}

public:
	CaesarCipher() : shiftValue(1) {
	}

	CaesarCipher(int value) : shiftValue(1) {
		setShiftValue(value);
	}

	void setShiftValue(int value) {
		if (value >= 1 && value <= 13) {
			shiftValue = value;
		}
	}

	string encryptMessage(const string& message) const {
		return encode(message);
	}

	string decode(const string& message) {
		int originalShift = shiftValue;
		shiftValue = 26 - shiftValue;
		string decodedMessage = encode(message);
		shiftValue = originalShift;
		return decodedMessage;
	}

	int getShiftValue() const {
		return shiftValue;
	}
};

class Rot13Cipher : public CaesarCipher {
public:

	Rot13Cipher() : CaesarCipher(13) {}

};

class RateLimiter {
private:
	int maxAttempts;
	int timeWindowSeconds;
	time_t attemptTimestamps[13];
	int attemptCount;
	int consecutiveWrong;

public:
	RateLimiter(int maxAttempts = 3, int timeWindowSeconds = 15)
		: maxAttempts(maxAttempts), timeWindowSeconds(timeWindowSeconds), attemptCount(0), consecutiveWrong(0) {

		for (int i = 0; i < 13; i++) {
			attemptTimestamps[i] = 0;
		}
	}

	bool isRateLimited() {
		cleanOldAttempts();
		return attemptCount >= maxAttempts;
	}

	void recordAttempt() {
		cleanOldAttempts();
		if (attemptCount < 13) {
			attemptTimestamps[attemptCount] = time(nullptr);
			attemptCount++;
		}
		consecutiveWrong++;
	}

	int getWaitTime() {
		if (!isRateLimited()) return 0;

		time_t now = time(nullptr);
		time_t oldest = attemptTimestamps[0];
		int elapsed = difftime(now, oldest);

		int waitTime = timeWindowSeconds - elapsed;
		    if (waitTime > 0) {
			    return waitTime;
		    } else {
			    return 0;
		    }
	}

	bool applyRateLimit() {
		if (!isRateLimited()) return false;

		int waitTime = getWaitTime();
		if (waitTime <= 0) {
			resetWindow();
			return false;
		}

		cout << "\nToo many failed attempts! Rate limit active." << endl;
		cout << "Please wait " << waitTime << " seconds before trying again." << endl;

		cout << "Waiting";
		time_t end = time(nullptr) + waitTime;
		int dots = 0;
		while (time(nullptr) < end) {
			if (time(nullptr) >= end - waitTime + dots + 1) {
				cout << "." << flush;
				dots++;
			}
		}
		cout << "\nRate limit lifted. You may try again.\n" << endl;

		resetWindow();
		return true;
	}

	void resetWindow() {
		for (int i = 0; i < attemptCount; i++) {
			attemptTimestamps[i] = 0;
		}
		attemptCount = 0;
	}

	void onCorrectGuess() {
		resetWindow();
		consecutiveWrong = 0;
	}

	void showStatus() {
		cleanOldAttempts();
		int remaining = maxAttempts - attemptCount;
		cout << "(" << remaining << "/" << maxAttempts << " attempts remaining)" << endl;
	}

private:
	void cleanOldAttempts() {
		time_t now = time(nullptr);
		int newCount = 0;

		for (int i = 0; i < attemptCount; i++) {
			int elapsed = difftime(now, attemptTimestamps[i]);
			if (elapsed < timeWindowSeconds) {
				attemptTimestamps[newCount] = attemptTimestamps[i];
				newCount++;
			}
		}

		for (int i = newCount; i < attemptCount; i++) {
			attemptTimestamps[i] = 0;
		}

		attemptCount = newCount;
	}
};

void clearBadInput() {
	cin.clear();
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

bool validYesNoWord(const string& input) {
	return input == "y" || input == "Y" ||
	       input == "yes" || input == "YES" || input == "Yes" ||
	       input == "n" || input == "N" ||
	       input == "no" || input == "NO" || input == "No";
}

bool isYes(const string& input) {
	return input == "y" || input == "Y" ||
	       input == "yes" || input == "YES" || input == "Yes";
}

string getYesNoResponse(const string& prompt) {
	string response;

	while (true) {
		cout << prompt;
		cin >> response;

		if (validYesNoWord(response)) {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return response;
		}

		cout << "Invalid input. Please enter y/n or yes/no." << endl;
		clearBadInput();
	}
}

int getShiftGuess() {
	int guess;

	while (true) {
		cout << "Enter your guess for the shift value (1-13) to decode the message: ";
		cin >> guess;

		if (cin.fail()) {
			cout << "Invalid input. Please enter an integer." << endl;
			clearBadInput();
		}
		else if (guess < 1 || guess > 13) {
			cout << "Invalid range. Enter a value from 1 to 13." << endl;
			clearBadInput();
		}
		else {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return guess;
		}
	}
}

int getShiftForEncoding() {
	int shift;

	while (true) {
		cout << "Enter a shift value (1-13) to encode the message accordingly: ";
		cin >> shift;

		if (cin.fail()) {
			cout << "Invalid input. Please enter an integer." << endl;
			clearBadInput();
		}
		else if (shift < 1 || shift > 13) {
			cout << "Invalid range. Enter a value from 1 to 13." << endl;
			clearBadInput();
		}
		else {
			cin.ignore(numeric_limits<streamsize>::max(), '\n');
			return shift;
		}
	}
}

string getLineInput(const string& prompt) {
	string message;
	cout << prompt;
	getline(cin, message);
	return message;
}

CaesarCipher* buildCipher(int shift) {
	CaesarCipher* ptr = nullptr;

	if (shift == 13) {
		ptr = new Rot13Cipher();
	}
	else {
		ptr = new CaesarCipher();
		ptr->setShiftValue(shift);
	}

	return ptr;
}

int main() {
	RateLimiter rateLimiter(3, 30);

	cout << "========== Welcome to the Cipher Program! ==========" << endl;
	cout << "Rate limiting active: 3 wrong guesses per 30 seconds" << endl << endl;

	string encodedMessage = "";

	while (true) {
		string wantsEncode = getYesNoResponse("\nDo you want to encode a new message? (y/n or yes/no): ");

		if (isYes(wantsEncode)) {
			string plainText = getLineInput("Enter the message to be encoded: ");
			int shift = getShiftForEncoding();

			CaesarCipher* cipherPtr = buildCipher(shift);

			encodedMessage = cipherPtr->encryptMessage(plainText);

			if (shift == 13) {
				cout << "Encoded message using Rot13 Cipher (shift value 13): " << encodedMessage << endl;
			}
			else {
				cout << "Encoded message using Caesar Cipher (shift value " << shift << "): " << encodedMessage << endl;
			}

			delete cipherPtr;
		}

		string wantsDecode = getYesNoResponse("Do you want to decode a message? (y/n or yes/no): ");

		if (!isYes(wantsDecode)) {
			break;
		}

		string capturedMessage;

		if (encodedMessage != "") {
			string useRecent = getYesNoResponse("Do you want to decode the recent captured message? (y/n or yes/no): ");

			if (isYes(useRecent)) {
				capturedMessage = encodedMessage;
			}
			else {
				capturedMessage = getLineInput("Enter the captured message: ");
			}
		}
		else {
			capturedMessage = getLineInput("Enter the captured message: ");
		}

		bool solved = false;

		rateLimiter.resetWindow();

		while (!solved) {
			cout << "\n ";
			rateLimiter.showStatus();

			int guess = getShiftGuess();

			if (rateLimiter.isRateLimited()) {
				if (rateLimiter.applyRateLimit()) {
					continue;
				}
			}

			CaesarCipher* cipherPtr = buildCipher(guess);
			string decodedMessage = cipherPtr->decode(capturedMessage);

			if (guess == 13) {
				cout << "Decoding message using Rot13 Cipher (shift value 13):" << endl;
			}
			else {
				cout << "Decoding message using Caesar Cipher (shift value " << guess << "):" << endl;
			}

			cout << "Encoded Message: " << capturedMessage << endl;
			cout << "Decoded message: " << decodedMessage << endl;

			delete cipherPtr;

			string correct = getYesNoResponse("Is the decoded message correct? (y/n or yes/no): ");

			if (isYes(correct)) {
				cout << "Congratulations! You decoded the message correctly." << endl;
				rateLimiter.onCorrectGuess();
				solved = true;
			}
			else {
				rateLimiter.recordAttempt();

				string tryAgain = getYesNoResponse("Do you want to try again with a different shift value? (y/n or yes/no): ");

				if (!isYes(tryAgain)) {
					solved = true;
				}
			}
		}
	}

	cout << "Exiting the program." << endl;

	return 0;
}