#include "main.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <numeric>

#include "WorkStealingThread.h"
#include "HalfStealingThread.h"
#include "WorkDealingThread.h"
#include "BoundedDeque.h"
#include "UnBoundedDeque.h"
#include "HalfDeque.h"

using namespace std;

int num_threads = 10; 
const int TASKS_PER_THREAD = 1000; 
int queue_size = TASKS_PER_THREAD * 10 * 2; 

vector<vector<Tasks*>> tmp; 
int total_time_work = 0;

void init_data() {
    total_time_work = 0;
    queue_size = TASKS_PER_THREAD * num_threads * 2;
    
    tmp.clear();
    tmp.resize(num_threads, vector<Tasks*>(TASKS_PER_THREAD, nullptr));

    for (int i = 0; i < num_threads; ++i) {
        for (int j = 0; j < TASKS_PER_THREAD; ++j) {
            tmp[i][j] = new Tasks();
            total_time_work += tmp[i][j]->getTime();
        }
    }
}

void destroy_data() {
    for (int i = 0; i < num_threads; ++i)
        for (int j = 0; j < TASKS_PER_THREAD; ++j)
            if (tmp[i][j]) delete tmp[i][j];
    tmp.clear();
}

void log_to_csv(string algorithm, string scenario, int threads, double time, long attempts, long successes, long tasksStolen) {
    string filename = "benchmark_results.csv";
    ifstream checkFile(filename);
    bool exists = checkFile.good();
    checkFile.close();

    ofstream file;
    file.open(filename, ios::app); 

    if (!exists) {
        file << "Algorithm,Threads,Scenario,Time(s),TotalAttempts,TotalSuccesses,TotalTasksStolen,SuccessRatio\n";
    }

    double ratio = (attempts > 0) ? (double)successes / attempts : 0.0;
    file << algorithm << "," << threads << "," << scenario << "," 
         << time << "," << attempts << "," << successes << "," 
         << tasksStolen << "," << ratio << "\n";
    
    file.close();
    cout << "  -> Logged: " << algorithm << " (" << threads << " threads) " << time << "s" << endl;
}

template <typename DequeType>
void distribute_tasks(DequeType** queues, string scenario) {
    if (scenario == "Single-Producer") {
        for (int i = 0; i < num_threads; ++i)
            for (int j = 0; j < TASKS_PER_THREAD; ++j)
                queues[0]->pushBottom(tmp[i][j]);
    } else if (scenario == "Uniform") {
        for (int i = 0; i < num_threads; ++i)
            for (int j = 0; j < TASKS_PER_THREAD; ++j)
                queues[i]->pushBottom(tmp[i][j]);
    } else if (scenario == "Random") {
        srand(42);
        for (int i = 0; i < num_threads; ++i) {
            for (int j = 0; j < TASKS_PER_THREAD; ++j) {
                int target = rand() % num_threads;
                queues[target]->pushBottom(tmp[i][j]);
            }
        }
    }
}

void distribute_std_queue(queue<Tasks*>* queues, string scenario) {
    if (scenario == "Single-Producer") {
        for (int i = 0; i < num_threads; ++i)
            for (int j = 0; j < TASKS_PER_THREAD; ++j)
                queues[0].push(tmp[i][j]);
    } else if (scenario == "Uniform") {
        for (int i = 0; i < num_threads; ++i)
            for (int j = 0; j < TASKS_PER_THREAD; ++j)
                queues[i].push(tmp[i][j]);
    } else if (scenario == "Random") {
        srand(42);
        for (int i = 0; i < num_threads; ++i) {
            for (int j = 0; j < TASKS_PER_THREAD; ++j) {
                int target = rand() % num_threads;
                queues[target].push(tmp[i][j]);
            }
        }
    }
}

void run_half(string scenario) {
    HalfDeque<Tasks*>** queues = new HalfDeque<Tasks*>*[num_threads];
    SimpleTDBarrier barrier(0);

    for (int i = 0; i < num_threads; ++i) queues[i] = new HalfDeque<Tasks*>();
    distribute_tasks(queues, scenario);

    auto start = chrono::high_resolution_clock::now();
    vector<thread> threads;
    vector<HalfStealingThread*> workers;

    for (int i = 0; i < num_threads; ++i) {
        workers.push_back(new HalfStealingThread(queues, i, num_threads, barrier));
        threads.emplace_back(&HalfStealingThread::run, workers[i]);
    }

    for (auto& t : threads) t.join();
    double duration = chrono::duration<double>(chrono::high_resolution_clock::now() - start).count();

    long totalAttempts = 0, totalSuccesses = 0, totalStolen = 0;
    for (auto w : workers) {
        totalAttempts += w->totalStealAttempts;
        totalSuccesses += w->totalStealSuccesses;
        totalStolen += w->totalTasksStolen;
        delete w;
    }
    log_to_csv("Half-Steal", scenario, num_threads, duration, totalAttempts, totalSuccesses, totalStolen);

    for (int i = 0; i < num_threads; ++i) delete queues[i];
    delete[] queues;
}

void run_unbounded(string scenario) {
    DEQue** queues = new DEQue*[num_threads];
    SimpleTDBarrier barrier(0);

    for (int i = 0; i < num_threads; ++i) queues[i] = new UnBoundedDeque(20);
    distribute_tasks(queues, scenario);

    auto start = chrono::high_resolution_clock::now();
    vector<thread> threads;
    vector<WorkStealingThread*> workers;

    for (int i = 0; i < num_threads; ++i) {
        workers.push_back(new WorkStealingThread(queues, i, num_threads, barrier));
        threads.emplace_back(&WorkStealingThread::run, workers[i]);
    }

    for (auto& t : threads) t.join();
    double duration = chrono::duration<double>(chrono::high_resolution_clock::now() - start).count();

    long totalAttempts = 0, totalSuccesses = 0, totalStolen = 0;
    for (auto w : workers) {
        totalAttempts += w->totalStealAttempts;
        totalSuccesses += w->totalStealSuccesses;
        totalStolen += w->totalTasksStolen;
        delete w;
    }
    log_to_csv("Unbounded", scenario, num_threads, duration, totalAttempts, totalSuccesses, totalStolen);

    for (int i = 0; i < num_threads; ++i) delete queues[i];
    delete[] queues;
}

void run_bounded(string scenario) {
    DEQue** queues = new DEQue*[num_threads];
    SimpleTDBarrier barrier(0);

    for (int i = 0; i < num_threads; ++i) queues[i] = new BoundedDeque(queue_size);
    distribute_tasks(queues, scenario);

    auto start = chrono::high_resolution_clock::now();
    vector<thread> threads;
    vector<WorkStealingThread*> workers;

    for (int i = 0; i < num_threads; ++i) {
        workers.push_back(new WorkStealingThread(queues, i, num_threads, barrier));
        threads.emplace_back(&WorkStealingThread::run, workers[i]);
    }

    for (auto& t : threads) t.join();
    double duration = chrono::duration<double>(chrono::high_resolution_clock::now() - start).count();

    long totalAttempts = 0, totalSuccesses = 0, totalStolen = 0;
    for (auto w : workers) {
        totalAttempts += w->totalStealAttempts;
        totalSuccesses += w->totalStealSuccesses;
        totalStolen += w->totalTasksStolen;
        delete w;
    }
    log_to_csv("Bounded", scenario, num_threads, duration, totalAttempts, totalSuccesses, totalStolen);

    for (int i = 0; i < num_threads; ++i) delete queues[i];
    delete[] queues;
}

void run_workdealing(string scenario) {
    queue<Tasks*>* queues = new queue<Tasks*>[num_threads];
    mutex* mutexes = new mutex[num_threads];
    SimpleTDBarrier barrier(0);

    distribute_std_queue(queues, scenario);

    auto start = chrono::high_resolution_clock::now();
    vector<thread> threads;
    vector<WorkSharingThread*> workers;

    for (int i = 0; i < num_threads; ++i) {
        workers.push_back(new WorkSharingThread(queues, i, num_threads, mutexes, barrier));
        threads.emplace_back(&WorkSharingThread::run, workers[i]);
    }

    for (auto& t : threads) t.join();
    double duration = chrono::duration<double>(chrono::high_resolution_clock::now() - start).count();

    long totalAttempts = 0, totalSuccesses = 0, totalStolen = 0;
    for (auto w : workers) {
        totalAttempts += w->totalStealAttempts;
        totalSuccesses += w->totalStealSuccesses;
        totalStolen += w->totalTasksStolen;
        delete w;
    }
    log_to_csv("WorkDealing", scenario, num_threads, duration, totalAttempts, totalSuccesses, totalStolen);

    delete[] queues;
    delete[] mutexes;
}

void run_scalability_suite(string scenario) {
    vector<int> thread_counts = {1, 2, 4, 8, 16, 32, 64};
    
    cout << "=== STARTING SCALABILITY TEST: " << scenario << " ===" << endl;

    for (int t : thread_counts) {
        num_threads = t; 
        cout << "\n--- Threads: " << num_threads << " ---" << endl;
        
        init_data(); 

        run_half(scenario);
        run_unbounded(scenario);
        run_bounded(scenario);
        run_workdealing(scenario);

        destroy_data(); 
    }
}

int main(int argc, char* argv[]) {
    string mode = "scalability"; 
    string scenario = "Single-Producer";

    if (argc > 1) mode = argv[1];
    if (argc > 2) scenario = argv[2];

    if (mode == "scalability") {
        run_scalability_suite(scenario);
    } else {
        init_data();
        if (mode == "half" || mode == "all") run_half(scenario);
        if (mode == "unbounded" || mode == "all") run_unbounded(scenario);
        if (mode == "bounded" || mode == "all") run_bounded(scenario);
        if (mode == "workdealing" || mode == "all") run_workdealing(scenario);
        destroy_data();
    }

    return 0;
}