#include <iostream>
#include <fstream>
#include <string>
#include <chrono>
#include <termios.h>
#include <unistd.h>

using namespace std;
using namespace std::chrono;

// turn off canonical mode + echo
void setRawMode(bool enable) {
    static struct termios oldt, newt;
    if (enable) {
        tcgetattr(STDIN_FILENO, &oldt);
        newt = oldt;
        newt.c_lflag &= ~(ICANON | ECHO);
        tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    } else {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    }
}

string loadFile(const string &path) {
    ifstream f(path);
    if(!f) {
        cerr << "Could not open file!\n";
        exit(1);
    }
    string content((istreambuf_iterator<char>(f)), istreambuf_iterator<char>());
    return content;
}

int main(int argc, char* argv[]) {
    if(argc < 2) {
        cout << "Usage: ./typing <file.txt>\n";
        return 0;
    }

    string text = loadFile(argv[1]);
    cout << "=== Typing Practice ===\n";
    cout << text << "\n\nStart typing below:\n\n";

    setRawMode(true);

    int correct = 0, total = 0;
    size_t idx = 0;
    auto start = steady_clock::now();

    char c;
    while(idx < text.size()) {
        if(read(STDIN_FILENO, &c, 1) == 1) {
            if(c == text[idx]) {
                correct++;
            }
            total++;
            idx++;
            cout << c << flush; // echo typed char
        }
    }

    auto end = steady_clock::now();
    setRawMode(false);

    double elapsed = duration_cast<milliseconds>(end - start).count()/1000.0;
    double wpm = (total/5.0) / (elapsed/60.0);
    double accuracy = (100.0 * correct / total);

    cout << "\n\n=== Results ===\n";
    cout << "Time: " << elapsed << " s\n";
    cout << "Chars typed: " << total << "\n";
    cout << "Correct: " << correct << "\n";
    cout << "Accuracy: " << accuracy << "%\n";
    cout << "Speed: " << wpm << " WPM\n";
}
