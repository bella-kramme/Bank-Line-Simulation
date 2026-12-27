/**
 * CSC232 - Data Structures
 * Missouri State University, Fall 2023
 *
 * @file    demo.cpp
 * @author  Xander Palermo <ajp2s@login.missouristate.edu>
 * @brief   Entry-point of the demo target.
 *          a demo of printing an Event Queue
 * @version 1.0.0
 * @date    09/02/2023
 *
 * @copyright Copyright (c) 2023 James R. Daehn
 */

#include "csc232.h"
#include "displayEventQueue.h"

int main(int argc, char* argv[])
{
    /******************
     * @brief a demo of printing an Event Queue
     *******************/
	std::cout << "Hello, Demo Target!" << std::endl;
    std::string filePath;
    filePath = "src\\main\\resources\\demo_data.txt";

    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> eventQueue;
    eventQueue = DataLoader::loadEvents(filePath);

    Event testDepartureEvent1 = Event(17,false);
    Event testDepartureEvent2 = Event(54,false);

    eventQueue.push(testDepartureEvent1);
    eventQueue.push(testDepartureEvent2);




//    cout<< "-------------------------------------------------" << std::endl;
//    cout<< "eventQueue Load Success: " << !eventQueue.empty() << std::endl;
//    cout<< "eventQueue Size of: " << eventQueue.size() << std::endl;
//    cout<< "-------------------------------------------------" << std::endl;


    displayEventQueue(eventQueue);

//    cout<< "\n\n\n-------------------------------------------------" << std::endl;
//    cout<< "eventQueue Preserve Success: " << !eventQueue.empty() << std::endl;

    cout<< "\n\ndemo end" << std::endl;
#if EXECUTE_PREAMBLE
	return csc232::Preamble(argc, argv);
#else
	return EXIT_SUCCESS;
#endif
}

int csc232::Preamble(int argc, char* argv[])
{
	// An input file to process
	std::string input_file;

	// Check to see if the user has supplied a specific input file for consumption
	if (argc > 1)
	{
		// It is expected as the first argument
		input_file = argv[1];
	}
	else
	{
		// Default input file
		input_file = "demo_data.txt";
	}

	// Open the file for reading
	std::ifstream data_file{ input_file, std::ios::in };

	if (!data_file)
	{
		std::cout << "Could not open \"" << input_file << "\"" << std::endl;
		return EXIT_FAILURE;
	}
	else
	{
		std::cout << "Successfully opened \"" << input_file << "\"";

		std::cout << "... will now close this file" << std::endl;
		if (data_file.is_open())
		{
			data_file.close();
		}
	}
	return EXIT_SUCCESS;
}
