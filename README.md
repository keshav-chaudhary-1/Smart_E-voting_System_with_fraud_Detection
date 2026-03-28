Project Abstract 
The Smart e-Voting System with Fraud Detection is designed to make online voting more secure and transparent. It allows registered users to vote digitally after proper authentication and prevents duplicate or fake votes using fraud-detection logic. The system has separate modules for authentication, voting, fraud monitoring, and result generation. Each vote is securely stored and counted without revealing the voter’s identity. The project aims to simulate a real-world electronic voting process that is safe, user-friendly, and tamper-proof using C as the main logic layer.

Project Approach and Architecture 
Our approach emphasizes modular development, clear data separation, and multi-layer integration.
The system is built using the C programming language for the core voting logic, and lightweight Node.js + HTML components for front-end interaction and data handling.
The project follows a modular architecture, where each module performs a distinct function:
•	auth.c → Handles voter authentication, login validation, and password checking. It verifies voter IDs from the data file and ensures that each user can vote only once.
•	vote.c → Manages the candidate list, displays voting options, records the voter’s choice, and securely saves the vote to a local file.
•	fraud.c → Implements fraud detection logic. It scans login attempts, detects duplicate votes or repeated IDs, and logs suspicious activity in fraud_alerts.json.
•	results.c → Aggregates votes from stored files, counts them accurately, and displays the final election results after all votes are cast.
•	structs.h → Contains the data structures used by all modules (e.g., Voter, Candidate, Result). It ensures consistent data exchange across modules.
•	main.c → Serves as the system controller. It coordinates the workflow between modules, initializes program execution, and manages file-handling routines.
Supporting Components	
•	data/ folder → Stores runtime data and logs in structured JSON format:
o	voters.json → Holds registered voter details.
o	candidates.json → Contains candidate names and IDs.
o	login_attempts.json → Tracks login history for fraud analysis.
o	fraud_alerts.json → Records any detected fraudulent activities.
•	index.html → Provides a basic user interface for front-end interaction. It can display voting information or results using a clean, responsive layout.
•	server.js → A lightweight Node.js server that connects the web interface with the backend data files. It can trigger C executables or handle JSON requests, enabling smooth communication between the UI and backend logic.
•	package.json / package-lock.json → Define the Node.js environment, listing dependencies (such as Express and CORS) required for running the server and managing project scripts.
Architectural Overview
1.	Backend Layer (C modules): Handles core logic — authentication, vote recording, fraud detection, and result computation.
2.	Data Layer (JSON storage): Maintains persistent data for voters, candidates, and activity logs using file handling.
3.	Frontend Layer (HTML + Node.js): Displays information, allows controlled access, and communicates with the backend.
All modules interact via structured data defined in structs.h, ensuring consistent communication and minimal coupling.
The architecture is lightweight, platform-independent, and optimized for 32-bit systems. It can easily be extended to use a database or GUI in future versions.


 

Tasks Completed 
Task Completed	: Team Member
Designed voter and candidate data structures	:	Keshav Chaudhary
Developed authentication and login module	 :   Misha Chauhan
Implemented secure voting module with validation	 :  Nitin Chauhan
Created fraud detection logic and flagging system :	  Aarushi Malik
Integrated modules and tested core functions :	 Entire Team



Challenges/Roadblocks 
One of the biggest challenges we faced was handling duplicate votes and data consistency while using file storage. We also had issues with inter-module communication when one function overwrote stored data unintentionally. Debugging and linking multiple C files together was time-consuming. Another challenge was ensuring fraud detection didn’t trigger false alerts.
To solve these, we used unique voter IDs, improved file-handling logic, and tested each function separately before merging. We also added logs to monitor suspicious behavior during test runs.
and one of challenges is that the webpage is working propery on the system with a range of data but when we test this on the real world data set so it crashed because data management is not effecient because in real world we have to handle a very large numbers people for casting their vote.
So, we need to implement the whattsapp architecture so that when everyone is voting simultaneously webpage can not crashed.

Project Outcome/Deliverables 

The main deliverable is a fully working C-based Smart e-Voting System with fraud detection. It can register users, verify identity, allow one-time voting, detect suspicious activity, and display results securely. Other deliverables include the source code files, report documentation, and sample test cases showing how fraudulent votes are caught and blocked.
Deliverables:
•	Fully functional C-based Smart e-Voting System
•	Source code with modular documentation (auth.c, vote.c, fraud.c, results.c)
•	Fraud detection report logs
•	Setup guide and backend documentation
•	Test case results for validation
Outcomes:
•	Achieved secure one-vote-per-user operation
•	Fraud detection correctly identifies duplicate voting attempts
•	Data securely stored and verified
•	Final results generated without manual interference

Progress Overview 
Almost 100% of the project is completed. The core modules (auth, vote, fraud, and results) are working as expected. The team is currently performing testing and writing the final report. We are slightly behind on UI enhancements but ahead in implementing fraud detection and data handling. The project is on track for final submission.In future we implement whattsapp architecture,which make it scalable.

Codebase Information 
Repository: https://github.com/keshav-chaudhary-1/Smart_E-voting_System_with_fraud_Detection

Testing and Validation Status 

Test Type	Status        :    (Pass/Fail)	:     Notes
Authentication with valid voter  :  Pass   :   	Login verified successfully
Duplicate vote attempt  :  Pass   :   Fraud detected correctly
Invalid voter ID test  :  Pass   :    Access denied
Result calculation test  : Pass   :   Working on accuracy of vote count
	

Deliverables Progress 
•	Authentication Module –   Completed
•	Voting Module –   Completed
•	Fraud Detection Module –   Completed
•	Result Calculation –   Completed
•	Testing & Documentation –   Completed
•	Final Report –  Completed
