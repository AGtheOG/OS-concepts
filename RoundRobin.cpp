void round_robin(vector<Process>& processes, int quantum) {
    queue<int> q;
    int time = 0, n = processes.size();
    vector<int> rem_bt(n);
    vector<bool> in_queue(n, false);

    for (int i = 0; i < n; ++i) {
        rem_bt[i] = processes[i].burst_time;
    }

    int completed = 0;
    while (completed < n) {
        // Add arriving processes to queue
        for (int i = 0; i < n; ++i) {
            if (!in_queue[i] && processes[i].arrival_time <= time) {
                q.push(i);
                in_queue[i] = true;
            }
        }

        if (q.empty()) {
            time++;
            continue;
        }

        int idx = q.front(); q.pop();

        int exec = min(quantum, rem_bt[idx]);
        time += exec;
        rem_bt[idx] -= exec;

        // Add newly arrived processes during execution
        for (int i = 0; i < n; ++i) {
            if (!in_queue[i] && processes[i].arrival_time <= time) {
                q.push(i);
                in_queue[i] = true;
            }
        }

        if (rem_bt[idx] > 0) {
            q.push(idx); // Requeue if not finished
        } else {
            processes[idx].completion_time = time;
            processes[idx].turnaround_time = time - processes[idx].arrival_time;
            processes[idx].waiting_time = processes[idx].turnaround_time - processes[idx].burst_time;
            completed++;
        }
    }
}
