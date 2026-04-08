# FreeRTOS-Queue-based-IPC-between-Sensor-Tasks-and-Receiver-FreeRTOS — Queue-based IPC between Sensor Tasks and Receiver 
A higher-priority Receiver task reads the messages and prints the values with timestamps. 
This shows how tasks can communicate safely and efficiently using queues in FreeRTOS.**

**Objective** 

Implement two sensor tasks (Temperature & Light) that periodically generate simulated 
data, send it via a FreeRTOS queue to a single higher-priority receiver task that prints the 
readings with real timestamps.

**Environment & Build** 

The program was developed in WSL Ubuntu using the gcc compiler and VS Code as the 
editor. The project is built using the command make clean && make all, which compiles the 
FreeRTOS kernel and the application. 

**Observations:**

1.	Concurrent Task Execution: The log output confirms that two separate tasks are operating in parallel. We can observe the Temperature task reporting data at 50605 ms and 51605 ms, while the Light task interleaves its data at 52329 ms. This validates that the FreeRTOS scheduler is correctly performing context switching between multiple tasks.
2.	Data Consistency via Queues: The receiver task successfully read the struct data without corruption. As seen in the output [Time: 52329 ms] Received: Light | Value: 665, the correct string identifier and integer value were paired together. This proves that the Queue mechanism safely transfers complex data types between tasks without race conditions.
3.	Stability over Time: The system was observed running for over 50 seconds (Timestamp: 54605 ms), with the Temperature value incrementing to 80 and Light value decrementing to 660. This indicates the system is stable and the high-priority Receiver is efficiently emptying the queue, preventing any queue-full errors or system crashes.

<img width="990" height="563" alt="image" src="https://github.com/user-attachments/assets/8615e0a3-1716-4ddd-80f2-eab4fab7b0bb" />
