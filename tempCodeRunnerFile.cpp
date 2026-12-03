#include <iostream>
#include <algorithm>
using namespace std;

struct Process {
    int pid, at, bt, priority;
    int ct, tat, wt;
};

int main() {
    Process p[4] = {
        {1, 0, 8, 4},
        {2, 3, 4, 1},
        {3, 4, 9, 3},
        {4, 5, 5, 2}
    };

    int time = 0;
    int completed = 0;
    bool done[4] = {false};

    while (completed < 4) {
        int idx = -1;

        for (int i = 0; i < 4; i++) {
            if (!done[i] && p[i].at <= time) {
                if (idx == -1 ||
                    p[i].priority < p[idx].priority) {
                    idx = i;
                }
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        time += p[idx].bt;
        p[idx].ct = time;
        p[idx].tat = p[idx].ct - p[idx].at;
        p[idx].wt = p[idx].tat - p[idx].bt;

        done[idx] = true;
        completed++;
    }

    cout << "PID\tAT\tBT\tPriority\tCT\tTAT\tWT\n";

    float totalWT = 0, totalTAT = 0;

    for (int i = 0; i < 4; i++) {
        cout << "P" << p[i].pid << "\t"
             << p[i].at << "\t"
             << p[i].bt << "\t"
             << p[i].priority << "\t\t"
             << p[i].ct << "\t"
             << p[i].tat << "\t"
             << p[i].wt << endl;

        totalWT += p[i].wt;
        totalTAT += p[i].tat;
    }

    cout << "\nAverage Waiting Time: " << totalWT / 4;
    cout << "\nAverage Turnaround Time: " << totalTAT / 4;

    return 0;
}