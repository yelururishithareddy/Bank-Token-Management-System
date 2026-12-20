Bank Token Management System Using Circular Queue

1. Project Overview

The Bank Token Management System is a menu-driven console application developed using C programming. It uses the Circular Queue data structure to manage customer tokens efficiently across multiple bank service counters.

The system provides separate queues for senior citizens and normal customers, ensuring priority service for senior citizens while maintaining an organized customer waiting system.

2. Problem Statement

Managing customer waiting lines manually in banks can lead to long waiting times, confusion, queue jumping and unfair service.

Senior citizens may also face difficulties while waiting for their turn.

This project aims to develop a simple digital token management system that provides an organized, fair and priority-based customer service process.

3. Objectives

* To manage customer waiting lines efficiently.
* To generate unique token numbers for customers.
* To provide priority service to senior citizens.
* To reduce confusion and maintain proper service order.
* To implement Circular Queue operations in a real-world application.

4. Data Structure Used

Circular Queue (Array-Based)

A Circular Queue is used to manage customer tokens. Unlike a linear queue, it reuses the empty spaces created after dequeue operations by wrapping the rear pointer back to the beginning of the array.

Queue Configuration

The system contains three bank service counters:

1. Cash Counter
2. Loan Counter
3. Enquiry Counter

Each counter has two separate circular queues:

* Senior Citizen Queue
* Normal Customer Queue

Senior citizens are served first, followed by normal customers.

Queue Properties

* Maximum capacity of each queue: 10 customers.
* Total number of counters: 3.
* Total circular queues: 6.
* Token numbers are generated globally and sequentially.

5. Features and Operations

The system provides six main operations:

1. Issue Token

* Accepts the customer’s name.
* Allows selection of a bank service counter.
* Identifies whether the customer is a senior citizen.
* Checks for duplicate customer names at the selected counter.
* Checks whether the selected queue is full.
* Generates and issues a unique token number.

2. Serve Next Customer

* Serves senior citizens first.
* Serves normal customers when the senior queue is empty.
* Removes the served customer from the queue.

3. Peek Next Customer

* Displays the next customer waiting at a selected counter.
* Does not remove the customer from the queue.

4. Cancel Token

* Accepts a token number.
* Searches for the token in all counters.
* Removes the selected waiting token while preserving queue order.

5. Search Token

* Searches for a token number.
* Displays the counter and queue type.
* Shows the number of customers ahead of the selected token.

6. Display All Queues

* Displays all three bank counters.
* Shows senior and normal customer queues separately.
* Displays front, rear and count values for each queue.

6. Circular Queue Operations

The following operations are implemented from scratch:

Enqueue (Insertion)

* Updates the rear pointer using the modulo operation.
* Inserts a new token into the queue.
* Increments the queue count.

Formula:

rear = (rear + 1) % MAX_SIZE

Dequeue (Deletion)

* Removes the customer at the front.
* Moves the front pointer forward.
* Decrements the queue count.

Formula:

front = (front + 1) % MAX_SIZE

Full Condition

count == MAX_SIZE

Empty Condition

count == 0

7. Time Complexity Analysis

Operation	Time Complexity
Enqueue	O(1)
Dequeue	O(1)
Peek	O(1)
Search	O(n)
Cancel Token	O(n)
Display Queue	O(n)
Duplicate Name Check	O(n)

Space Complexity: O(MAX_SIZE) per circular queue.

The system uses a fixed-size array for each queue and does not require dynamic memory allocation.

Note: The basic enqueue and dequeue operations take O(1) time. The complete token-issuing operation includes duplicate checking, which takes O(n) time.

8. Technologies Used

* Programming Language: C
* Data Structure: Circular Queue
* Compiler: GCC
* Application Type: Console-Based Application

9. How to Compile and Run

Step 1: Compile the Program

gcc bank_token.c -o bank_token

Step 2: Run the Program

On Linux or macOS:

./bank_token

On Windows:

bank_token.exe

10. Sample Program Menu

====== BANK TOKEN MANAGEMENT SYSTEM (Circular Queue) ======
1. Issue token
2. Serve next customer
3. Peek next customer
4. Cancel token
5. Search token
6. Display all queues
0. Exit
Enter choice:

The program displays appropriate messages for successful operations, empty queues, full queues, duplicate customers, invalid inputs and unavailable tokens.

11. Limitations

* Each circular queue has a fixed capacity of 10 customers.
* The application is console-based.
* Customer information is stored temporarily in memory.
* All customer data is lost when the program exits.
* The system does not currently estimate waiting time.

12. Future Enhancements

* Develop a graphical user interface (GUI).
* Add a web-based banking token system.
* Implement SMS notifications for customers.
* Store customer information using files or databases.
* Add estimated waiting time for each customer.

13. Team Members

Sl. No.	Name	USN
1	Yeluru Rishitha Reddy	1DS25AI126
2	Veginati Sanjana Harini	1DS25AI122
3	Tanisha Mahesh Belagavi	1DS25AI112
4	Nithyashree K L	1DS25AI067

14. Conclusion

The Bank Token Management System demonstrates the practical implementation of the Circular Queue data structure in a real-world banking environment.

It efficiently manages customer waiting lines, reuses memory, maintains service order and provides priority service to senior citizens.

This project helps understand how data structures can be applied to solve real-life problems using C programming.

⸻

Project: Bank Token Management System Using Circular Queue

Course: Data Structures and Applications

Programming Language: C

