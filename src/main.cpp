#include <Arduino.h>
#include <iostream>

const int redPin = 23;
const int greenPin = 22;
const int bluePin = 21;

const std::string commandName = "set";
const int minRGBCommandLength = 9;
const int maxRGBCommandLength = 15;

const char delimiter = ' ';

void rgbCommandHandler();

std::string getRGBCommand();

std::vector<std::string> spliter(std::string &input);

std::tuple<bool, int> tryParseRGBValue(std::string &rgbValue);

void execute(int &redValue, int &greenValue, int &blueValue);

void setup() {
    Serial.begin(115200);

    pinMode(redPin, OUTPUT);
    pinMode(greenPin, OUTPUT);
    pinMode(bluePin, OUTPUT);

    Serial.println("Hello, ESP32 is working!");
    Serial.println("Input yor command to set up RGB bulb.");
    Serial.println("Example command: set <redValue> <greenValue> <blueValue>");
    Serial.println();
}

void loop() {
    if (Serial.available() > 0) {
        rgbCommandHandler();
    }
}

void rgbCommandHandler() {
    std::string command = getRGBCommand();

    if (command.length() < minRGBCommandLength
        || command.length() > maxRGBCommandLength) {
        Serial.println("Invalid input values.");
        Serial.println();
        return;
    }

    std::vector<std::string> splitCommand = spliter(command);

    if (splitCommand.empty()
        || splitCommand.capacity() < 3
        || splitCommand.capacity() > 4
        || splitCommand[0].empty()
        || splitCommand[1].empty()
        || splitCommand[2].empty()) {
        Serial.println("Invalid input values.");
        Serial.println();
        return;
    }

    if (splitCommand[0] != commandName) {
        Serial.print("Unknown command: ");
        Serial.println(splitCommand[0].c_str());
        Serial.println();
        return;
    }

    int rgb[3] = {0, 0, 0};

    for (int i = 0; i < 3; i++) {
        auto [isValidCommand, color] = tryParseRGBValue(splitCommand[i + 1]);
        rgb[i] = color;

        if (!isValidCommand) {
            return;
        }
    }

    execute(rgb[0], rgb[1], rgb[2]);
}

std::string getRGBCommand() {
    String inputCommand = Serial.readStringUntil('\n');
    inputCommand.toLowerCase();

    return std::string(inputCommand.c_str());
}

std::vector<std::string> spliter(std::string &input) {
    std::vector<std::string> result;

    int startSplitPosition = 0;
    for (int i = 0; i < input.length(); i++) {
        if (input[i] == delimiter) {
            result.push_back(input.substr(startSplitPosition, i - startSplitPosition));
            startSplitPosition = i + 1;
        }
    }

    result.push_back(input.substr(startSplitPosition));

    return result;
}

std::tuple<bool, int> tryParseRGBValue(std::string &rgbValue) {
    for (char c: rgbValue) {
        if (!isdigit(c)) {
            Serial.println("Value is not a number!!!");
            Serial.println(rgbValue.c_str());
            return {false, 0};
        }
    }

    int color = std::stoi(rgbValue);
    if (color > 255 || color < 0) {
        Serial.println("Color value should be between 0 and 255!!!");
        Serial.println(color);
        return {false, 0};
    }

    return {true, color};
}

void execute(int &redValue, int &greenValue, int &blueValue) {
    analogWrite(redPin, redValue);
    analogWrite(greenPin, greenValue);
    analogWrite(bluePin, blueValue);

    Serial.print("RGB command executed with: ");
    Serial.print(redValue);
    Serial.print(" ");
    Serial.print(greenValue);
    Serial.print(" ");
    Serial.println(blueValue);
}
