void priority_scheduling(vector<Process>& processes) {
    int time = 0, completed = 0;
    int n = processes.size();
    vector<bool> done(n, false);

    while (completed < n) {
        int idx = -1, highest = INT_MAX;
        for (int i = 0; i < n; ++i) {
            if (!done[i] && processes[i].arrival_time <= time && processes[i].priority < highest) {
                highest = processes[i].priority;
                idx = i;
            }
        }

        if (idx == -1) {
            time++;
            continue;
        }

        Process& p = processes[idx];
        time += p.burst_time;
        p.completion_time = time;
        p.turnaround_time = p.completion_time - p.arrival_time;
        p.waiting_time = p.turnaround_time - p.burst_time;
        done[idx] = true;
        completed++;
    }
}
