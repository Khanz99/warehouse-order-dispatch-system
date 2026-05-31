// 24220825
// KHANYISILE MASHIBINE
// COS2611 - Assessment 1: Warehouse Order Dispatch System

#include <iostream>
#include <queue>
#include <stack>
#include <vector>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <string>

// ─────────────────────────────────────────────
//  CONSTANTS — change these to adjust simulation
// ─────────────────────────────────────────────
const int TIME_STEPS     = 30;
const int TRUCK_CAPACITY = 5;

// ─────────────────────────────────────────────
//  ORDER STRUCT
//  Represents one order currently sitting in a queue
// ─────────────────────────────────────────────
struct Order {
    int  timeStep;        // time step the order arrived
    char type;            // 'S', 'M', or 'B'
    int  processingTime;  // remaining time units (decrements each step)
};

// ─────────────────────────────────────────────
//  LOGGED ORDER STRUCT
//  Immutable snapshot recorded when the order is created
// ─────────────────────────────────────────────
struct LoggedOrder {
    int  timeStep;
    char type;
    int  processingTime;  // original processing time at creation
};

// ─────────────────────────────────────────────
//  HELPER: print queue contents without modifying it
//  Works on a copy so the real queue is untouched
// ─────────────────────────────────────────────
void printQueue(std::queue<Order> q) {
    if (q.empty()) {
        std::cout << "[]";
        return;
    }
    std::cout << "[";
    while (!q.empty()) {
        Order o = q.front();
        q.pop();
        std::cout << o.type << "(" << o.processingTime << ")";
        if (!q.empty()) std::cout << ", ";
    }
    std::cout << "]";
}

// ─────────────────────────────────────────────
//  HELPER: print stack top-to-bottom without destroying it
// ─────────────────────────────────────────────
void printStack(std::stack<std::string> s) {
    if (s.empty()) {
        std::cout << "empty" << std::endl;
        return;
    }
    std::vector<std::string> items;
    while (!s.empty()) {
        items.push_back(s.top());
        s.pop();
    }
    std::cout << "Top -> " << items[0] << std::endl;
    for (size_t i = 1; i < items.size(); i++) {
        std::cout << "        " << items[i] << std::endl;
    }
    std::cout << "Bottom" << std::endl;
}

// ─────────────────────────────────────────────
//  HELPER: randomly pick an order type
// ─────────────────────────────────────────────
char randomType() {
    int r = rand() % 3;
    if (r == 0) return 'S';
    if (r == 1) return 'M';
    return 'B';
}

// ─────────────────────────────────────────────
//  MAIN
// ─────────────────────────────────────────────
int main() {

    srand(static_cast<unsigned int>(time(nullptr)));

    // ── Queues (one per order type) ──
    std::queue<Order> Queue_S;
    std::queue<Order> Queue_M;
    std::queue<Order> Queue_B;

    // ── Dispatched trucks stack ──
    std::stack<std::string> TruckStack;

    // ── Truck counters: how many trucks dispatched per type ──
    int truckCounters[3] = {0, 0, 0}; // 0=S, 1=M, 2=B

    // ── Processed count per type: resets to 0 after each truck dispatch ──
    // Mirrors pseudocode's processed_count[queue_type]
    int processedCount[3] = {0, 0, 0};

    // ── Order log for final table ──
    std::vector<LoggedOrder> OrderLog;

    // ── Parallel arrays so we can loop over all three types cleanly ──
    char               types[3]  = {'S', 'M', 'B'};
    std::queue<Order>* queues[3] = {&Queue_S, &Queue_M, &Queue_B};

    std::cout << "==========================================" << std::endl;
    std::cout << "   WAREHOUSE ORDER DISPATCH SIMULATION    " << std::endl;
    std::cout << "==========================================" << std::endl;

    // ─────────────────────────────────────────
    //  SIMULATION LOOP  (pseudocode: FOR time = 1 TO time_steps)
    // ─────────────────────────────────────────
    for (int time = 1; time <= TIME_STEPS; time++) {

        std::cout << "\n------------------------------------------" << std::endl;
        std::cout << "Time Step: " << time                          << std::endl;
        std::cout << "------------------------------------------" << std::endl;

        // ── GENERATE NEW ORDERS ──
        // pseudocode: SET num_new_orders = random integer from 0 to 3
        int numNew = rand() % 4;
        std::vector<char> newArrivals;

        for (int i = 0; i < numNew; i++) {
            char orderType = randomType();
            int  procTime  = (rand() % 4) + 1;  // 1–4 time units

            Order o = {time, orderType, procTime};

            if      (orderType == 'S') Queue_S.push(o);
            else if (orderType == 'M') Queue_M.push(o);
            else                       Queue_B.push(o);

            // Log with original processing time
            OrderLog.push_back({time, orderType, procTime});
            newArrivals.push_back(orderType);
        }

        // Print new arrivals
        std::cout << "New Orders: ";
        if (newArrivals.empty()) {
            std::cout << "(none)";
        } else {
            for (size_t i = 0; i < newArrivals.size(); i++) {
                std::cout << newArrivals[i];
                if (i < newArrivals.size() - 1) std::cout << ", ";
            }
        }
        std::cout << std::endl;

        // ── PROCESS QUEUES ──
        // pseudocode: FOR each queue_type IN ['S','M','B']
        //               DECREMENT front order's processing_time by 1
        //               IF <= 0: remove, increment processed_count
        //               IF processed_count >= truck_capacity: dispatch truck
        for (int idx = 0; idx < 3; idx++) {
            char               t = types[idx];
            std::queue<Order>& q = *queues[idx];

            if (!q.empty()) {
                q.front().processingTime--;

                if (q.front().processingTime <= 0) {
                    q.pop();
                    processedCount[idx]++;

                    if (processedCount[idx] >= TRUCK_CAPACITY) {
                        truckCounters[idx]++;
                        std::string label = "Truck"
                                          + std::to_string(truckCounters[idx])
                                          + "[" + t + "]";
                        TruckStack.push(label);
                        processedCount[idx] = 0;

                        std::cout << "  >> DISPATCHED: " << label << std::endl;
                    }
                }
            }
        }

        // ── PRINT QUEUE STATES ──
        std::cout << "Queue S: "; printQueue(Queue_S); std::cout << std::endl;
        std::cout << "Queue M: "; printQueue(Queue_M); std::cout << std::endl;
        std::cout << "Queue B: "; printQueue(Queue_B); std::cout << std::endl;

        // ── PRINT DISPATCHED TRUCKS STACK ──
        std::cout << "Stack: ";
        printStack(TruckStack);
    }

    // ─────────────────────────────────────────
    //  FINAL GENERATED ORDERS TABLE
    // ─────────────────────────────────────────
    std::cout << "\n==========================================" << std::endl;
    std::cout << "  Generated Orders (time_step,type,processing_time):" << std::endl;
    std::cout << "==========================================" << std::endl;
    std::cout << std::left
              << std::setw(12) << "time_step"
              << std::setw(8)  << "type"
              << "processing_time" << std::endl;
    std::cout << "------------------------------------------" << std::endl;
    for (const LoggedOrder& o : OrderLog) {
        std::cout << std::left
                  << std::setw(12) << o.timeStep
                  << std::setw(8)  << o.type
                  << o.processingTime << std::endl;
    }
    std::cout << "\nTotal orders generated: " << OrderLog.size() << std::endl;
    std::cout << "Trucks dispatched:      "
              << (truckCounters[0] + truckCounters[1] + truckCounters[2]) << std::endl;

    return 0;
}
