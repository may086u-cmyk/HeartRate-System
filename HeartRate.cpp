#include <iostream>
#include <fstream>
#include <string>
using namespace std;

class HeartRate {
private:
    string acts[10];
    int rate[10];
    int count;

public:
    HeartRate() : count(0) {}
    
    void add(string n, int r) {
        if (count < 10) {
            acts[count] = n;
            rate[count] = r;
            count++;
        }
    }

    void bubbleSort() {
        int temp;
        for (int iteration = 1; iteration < count; iteration++) {
            for (int index = 0; index < count - iteration; index++) {
                if (rate[index] > rate[index + 1]) {
                    temp = rate[index];
                    rate[index] = rate[index + 1];
                    rate[index + 1] = temp;
                    
                    string tempName = acts[index];
                    acts[index] = acts[index + 1];
                    acts[index + 1] = tempName;
                }
            }
        }
    }

    int binarySearch(int searchItem) const {
        int first = 0, last = count - 1, mid;
        bool found = false;
        while (first <= last && !found) {
            mid = (first + last) / 2;
            if (rate[mid] == searchItem) found = true;
            else if (rate[mid] > searchItem) last = mid - 1;
            else first = mid + 1;
        }
        return (found ? mid : -1);
    }

    void saveToFile(string filename) const {
        ofstream outFile(filename);
        if (outFile.is_open()) {
            for (int i = 0; i < count; i++) {
                outFile << acts[i] << " " << rate[i] << endl;
            }
            outFile.close();
        }
    }

    void show() const {
        for (int i = 0; i < count; i++) {
            cout << acts[i] << ": " << rate[i] << " bpm" << endl;
        }
    }

    void getMinMax(int &min, int &max) const {
        min = rate[0];
        max = rate[0];
        for (int i = 1; i < count; i++) {
            if (rate[i] < min) min = rate[i];
            if (rate[i] > max) max = rate[i];
        }
    }

    void changeValue(int &x) const {
        x = x * 2;
    }
};

int main() {
    HeartRate hr;
    hr.add("Nawm", 55);
    hr.add("Jari", 145);
    hr.add("Mashy", 72);
    hr.add("Drasah", 78);
    
    hr.bubbleSort();
    hr.show();

    int minRate, maxRate;
    hr.getMinMax(minRate, maxRate);
    cout << "\nMin: " << minRate << " bpm | Max: " << maxRate << " bpm" << endl;

    int test = 50;
    hr.changeValue(test);
    cout << "Reference test: " << test << endl;

    hr.saveToFile("output.txt");
    return 0;
}