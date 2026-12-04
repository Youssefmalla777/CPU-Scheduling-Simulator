#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <algorithm>
#include <iomanip>
#include <stdexcept>
using namespace std;

struct Process { string pid; int arrival, burst, priority, order; };
struct Segment { string pid; int start, end; };
struct Result {
    Process p; int start, completion, waiting, turnaround, response;
};
struct Schedule {
    string name;
    vector<Segment> chart;
    vector<Result> results;
    double avgWaiting = 0, avgTurnaround = 0, avgResponse = 0;
};

vector<Process> readProcesses(const string& filename) {
    ifstream file(filename);
    if (!file) throw runtime_error("Cannot open " + filename);
    vector<Process> v;
    string line; int order = 0;
    while (getline(file, line)) {
        if (line.empty() || line[0] == '#') continue;
        stringstream ss(line); Process p;
        if (!(ss >> p.pid >> p.arrival >> p.burst >> p.priority)) continue;
        if (p.arrival < 0 || p.burst <= 0)
            throw runtime_error("Arrival must be >= 0 and burst must be > 0.");
        p.order = order++;
        v.push_back(p);
    }
    if (v.empty()) throw runtime_error("No valid processes in input file.");
    return v;
}

Schedule run(const vector<Process>& input, bool priorityMode) {
    Schedule s;
    s.name = priorityMode ? "Priority (Non-Preemptive)" : "FCFS";
    vector<Process> pending = input;
    int now = 0;
    while (!pending.empty()) {
        auto chosen = pending.end();
        for (auto it = pending.begin(); it != pending.end(); ++it) {
            if (it->arrival > now) continue;
            if (chosen == pending.end()) { chosen = it; continue; }
            bool better;
            if (priorityMode) {
                better = it->priority < chosen->priority ||
                    (it->priority == chosen->priority &&
                     (it->arrival < chosen->arrival ||
                      (it->arrival == chosen->arrival && it->order < chosen->order)));
            } else {
                better = it->arrival < chosen->arrival ||
                    (it->arrival == chosen->arrival && it->order < chosen->order);
            }
            if (better) chosen = it;
        }
        if (chosen == pending.end()) {
            int next = pending.front().arrival;
            for (const auto& p : pending) next = min(next, p.arrival);
            s.chart.push_back({"IDLE", now, next});
            now = next;
            continue;
        }
        Process p = *chosen;
        pending.erase(chosen);
        int start = now, finish = start + p.burst;
        s.chart.push_back({p.pid, start, finish});
        s.results.push_back({p, start, finish, start-p.arrival,
                             finish-p.arrival, start-p.arrival});
        now = finish;
    }
    sort(s.results.begin(), s.results.end(), [](const Result& a, const Result& b) {
        return a.p.order < b.p.order;
    });
    for (const auto& r : s.results) {
        s.avgWaiting += r.waiting;
        s.avgTurnaround += r.turnaround;
        s.avgResponse += r.response;
    }
    double n = static_cast<double>(s.results.size());
    s.avgWaiting /= n; s.avgTurnaround /= n; s.avgResponse /= n;
    return s;
}

void printSchedule(const Schedule& s) {
    cout << "\\n=== " << s.name << " ===\\nGantt Chart:\\n";
    for (const auto& x : s.chart) cout << "| " << x.pid << " ";
    cout << "|\\n";
    if (!s.chart.empty()) {
        cout << s.chart.front().start;
        for (const auto& x : s.chart) cout << setw(5) << x.end;
        cout << "\\n";
    }
    cout << left << setw(8) << "PID" << setw(9) << "Arrival"
         << setw(8) << "Burst" << setw(9) << "Priority"
         << setw(8) << "Start" << setw(11) << "Complete"
         << setw(9) << "Waiting" << setw(12) << "Turnaround"
         << "Response\\n";
    for (const auto& r : s.results)
        cout << left << setw(8) << r.p.pid << setw(9) << r.p.arrival
             << setw(8) << r.p.burst << setw(9) << r.p.priority
             << setw(8) << r.start << setw(11) << r.completion
             << setw(9) << r.waiting << setw(12) << r.turnaround
             << r.response << "\\n";
    cout << fixed << setprecision(2)
         << "Average Waiting Time: " << s.avgWaiting
         << "\\nAverage Turnaround Time: " << s.avgTurnaround
         << "\\nAverage Response Time: " << s.avgResponse << "\\n";
}

int main() {
    try {
        vector<Process> processes = readProcesses("processes.txt");
        Schedule fcfs = run(processes, false);
        Schedule priority = run(processes, true);
        printSchedule(fcfs);
        printSchedule(priority);
        cout << "\\n=== Comparison ===\\n"
             << left << setw(28) << "Metric" << setw(15) << "FCFS" << "Priority\\n"
             << setw(28) << "Average Waiting Time" << setw(15) << fcfs.avgWaiting << priority.avgWaiting << "\\n"
             << setw(28) << "Average Turnaround Time" << setw(15) << fcfs.avgTurnaround << priority.avgTurnaround << "\\n"
             << setw(28) << "Average Response Time" << setw(15) << fcfs.avgResponse << priority.avgResponse << "\\n";
    } catch (const exception& e) {
        cerr << "Error: " << e.what() << "\\n";
        return 1;
    }
    return 0;
}
