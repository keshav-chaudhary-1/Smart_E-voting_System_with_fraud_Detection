// structs.h - Data Structure Definitions
// Defines structures for voters, candidates, votes, and fraud alerts

#ifndef STRUCTS_H
#define STRUCTS_H

#include <time.h>

// Maximum array sizes
#define MAX_VOTERS 100
#define MAX_CANDIDATES 10
#define MAX_VOTES 100
#define MAX_FRAUD_ALERTS 50
#define MAX_NAME_LENGTH 100
#define MAX_ID_LENGTH 20
#define MAX_PASSWORD_LENGTH 64
#define MAX_PARTY_LENGTH 50

// Voter structure
typedef struct {
    char voterId[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    char password[MAX_PASSWORD_LENGTH]; // Hashed password
    int hasVoted;                       // 0 = not voted, 1 = voted
    int verified;                       // 0 = not verified, 1 = verified
    time_t votedAt;                     // Timestamp when voted
    int isActive;                       // 0 = inactive, 1 = active
} Voter;

// Candidate structure
typedef struct {
    char candidateId[MAX_ID_LENGTH];
    char name[MAX_NAME_LENGTH];
    char party[MAX_PARTY_LENGTH];
    int voteCount;                      // Number of votes received
    int isActive;                       // 0 = inactive, 1 = active
} Candidate;

// Vote record structure (encrypted)
typedef struct {
    char voteToken[65];                 // SHA-256 hash (64 chars + null)
    char candidateId[MAX_ID_LENGTH];
    time_t timestamp;
    int verified;                       // 0 = not verified, 1 = verified
} VoteRecord;

// Fraud alert structure
typedef struct {
    char alertId[MAX_ID_LENGTH];
    char type[50];                      // Type of fraud detected
    char voterId[MAX_ID_LENGTH];
    time_t timestamp;
    int severity;                       // 1 = low, 2 = medium, 3 = high
    int resolved;                       // 0 = unresolved, 1 = resolved
    char notes[200];
} FraudAlert;

// Login attempt tracking
typedef struct {
    char voterId[MAX_ID_LENGTH];
    int attemptCount;
    time_t lastAttempt;
    int isLocked;                       // 0 = not locked, 1 = locked
} LoginAttempt;

// Election results structure
typedef struct {
    char candidateId[MAX_ID_LENGTH];
    char candidateName[MAX_NAME_LENGTH];
    char party[MAX_PARTY_LENGTH];
    int votes;
    float percentage;
} ElectionResult;

// System state structure
typedef struct {
    Voter voters[MAX_VOTERS];
    int voterCount;
    
    Candidate candidates[MAX_CANDIDATES];
    int candidateCount;
    
    VoteRecord votes[MAX_VOTES];
    int voteCount;
    
    FraudAlert fraudAlerts[MAX_FRAUD_ALERTS];
    int fraudAlertCount;
    
    LoginAttempt loginAttempts[MAX_VOTERS];
    int loginAttemptCount;
    
    int electionActive;                 // 0 = inactive, 1 = active
} SystemState;

#endif // STRUCTS_H