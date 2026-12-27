#ifndef LOADER_H
#define LOADER_H

#include <iostream>
#include <fstream>
#include <string>
#include <vector>

#include "csc232.h"  

struct Event {
    int time;               // The time at which the event occurs.
    bool isArrival;         // Indicates whether the event is an arrival (true) or a departure (false).
    int transactionTime;    // The transaction time associated with the event.
    int waitTime;
    int whichTeller;

    /**
     * @brief Constructor for creating an Event.
     * @param t The time at which the event occurs.
     * @param arrival Indicates whether the event is an arrival (true) or a departure (false).
     */
    Event(int t, bool arrival) : time(t), isArrival(arrival), transactionTime(0), waitTime(0), whichTeller(-1) {}

    /**
     * @brief Comparison function for priority queue.
     * @param other Another Event object to compare against.
     * @return True if this event occurs later in time than the other event.
     */
    bool operator>(const Event& other) const {
        return time > other.time;
    }

    [[nodiscard]] std::string toString() const {
        std::string result = (isArrival == 1) ? "Arrival " : "Departure ";
        std::string timeStringRepresentaion = std::to_string(time);
        result = result + "to be processed at time: \t\t" + timeStringRepresentaion;
        return result;
    }
};

/**
 * @brief Class responsible for loading events from a file.
 */
class DataLoader {
public:
    /**
     * @brief Loads events from the given file into a priority queue.
     * @param fileName The name of the file containing arrival and transaction times.
     * @return A priority queue of events sorted by time.
     */
    static std::priority_queue<Event, std::vector<Event>, std::greater<Event>> loadEvents(const std::string& fileName) {
        std::priority_queue<Event, std::vector<Event>, std::greater<Event>> eventQueue;

        std::ifstream inputFile(fileName);

        if (!inputFile.is_open()) {
            // Print an error message if the file cannot be opened.
            std::cerr << "Error opening file: " << fileName << std::endl;
            return eventQueue; // Return an empty queue if the file cannot be opened.
        }

        int arrivalTime, transactionTime;

        // Read arrival and transaction times from the file.
        while (inputFile >> arrivalTime >> transactionTime) {
            // Create an Event for each arrival and set the transaction time.
            Event arrivalEvent(arrivalTime, true);
            arrivalEvent.transactionTime = transactionTime;
            eventQueue.push(arrivalEvent); // Add the event to the priority queue.
        }

        inputFile.close(); // Close the file.

        return eventQueue; // Return the priority queue of events.
    }
};

#endif // LOADER_H