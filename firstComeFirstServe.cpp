void fcfs(vector<Process>& processes) {
    sort(processes.begin(), processes.end(), [](Process a, Process b) {
        return a.arrival_time < b.arrival_time;
    });

    int time = 0;
    for (auto& p : processes) {
        if (time < p.arrival_time) time = p.arrival_time;
        p.completion_time = time + p.burst_time;
        p.turnaround_time = p.completion_time - p.arrival_time;
        p.waiting_time = p.turnaround_time - p.burst_time;
        time = p.completion_time;
    }
}
