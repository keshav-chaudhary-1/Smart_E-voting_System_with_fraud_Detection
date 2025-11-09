// auth.c - Authentication Module
// Handles voter login and ID verification

#include <stdio.h>
#include <string.h>
#include <time.h>
#include "./structs.h"

#define MAX_LOGIN_ATTEMPTS 3
#define ADMIN_PASSWORD "admin123"

// Simple hash function for password (for demonstration)
// In production, use a proper cryptographic hash like SHA-256
void hashPassword(const char* password, char* hashed) {
    unsigned long hash = 5381;
    int c;
    const char* str = password;
    
    while ((c = *str++)) {
        hash = ((hash << 5) + hash) + c;
    }
    
    sprintf(hashed, "%lu", hash);
}

// Initialize default voters
void initializeVoters(SystemState* state) {
    // Voter 1: Keshav Chaudhary
    strcpy(state->voters[0].voterId, "V001");
    strcpy(state->voters[0].name, "Keshav Chaudhary");
    hashPassword("pass001", state->voters[0].password);
    state->voters[0].hasVoted = 0;
    state->voters[0].verified = 1;
    state->voters[0].isActive = 1;
    
    // Voter 2: Misha Chauhan
    strcpy(state->voters[1].voterId, "V002");
    strcpy(state->voters[1].name, "Misha Chauhan");
    hashPassword("pass002", state->voters[1].password);
    state->voters[1].hasVoted = 0;
    state->voters[1].verified = 1;
    state->voters[1].isActive = 1;
    
    // Voter 3: Nitin Chauhan
    strcpy(state->voters[2].voterId, "V003");
    strcpy(state->voters[2].name, "Nitin Chauhan");
    hashPassword("pass003", state->voters[2].password);
    state->voters[2].hasVoted = 0;
    state->voters[2].verified = 1;
    state->voters[2].isActive = 1;
    
    // Voter 4: Aarushi Malik
    strcpy(state->voters[3].voterId, "V004");
    strcpy(state->voters[3].name, "Aarushi Malik");
    hashPassword("pass004", state->voters[3].password);
    state->voters[3].hasVoted = 0;
    state->voters[3].verified = 1;
    state->voters[3].isActive = 1;
    
    state->voterCount = 4;
}

// Find voter by ID
Voter* findVoterById(SystemState* state, const char* voterId) {
    for (int i = 0; i < state->voterCount; i++) {
        if (strcmp(state->voters[i].voterId, voterId) == 0) {
            return &state->voters[i];
        }
    }
    return NULL;
}

// Find or create login attempt record
LoginAttempt* findLoginAttempt(SystemState* state, const char* voterId) {
    // Search for existing record
    for (int i = 0; i < state->loginAttemptCount; i++) {
        if (strcmp(state->loginAttempts[i].voterId, voterId) == 0) {
            return &state->loginAttempts[i];
        }
    }
    
    // Create new record if not found
    if (state->loginAttemptCount < MAX_VOTERS) {
        LoginAttempt* attempt = &state->loginAttempts[state->loginAttemptCount];
        strcpy(attempt->voterId, voterId);
        attempt->attemptCount = 0;
        attempt->isLocked = 0;
        state->loginAttemptCount++;
        return attempt;
    }
    
    return NULL;
}

// Verify voter credentials
int verifyVoter(SystemState* state, const char* voterId, const char* password, char* errorMsg) {
    // Find login attempt record
    LoginAttempt* attempt = findLoginAttempt(state, voterId);
    
    // Check if account is locked
    if (attempt && attempt->isLocked) {
        strcpy(errorMsg, "Account locked due to multiple failed attempts");
        return -1; // Account locked
    }
    
    // Find voter
    Voter* voter = findVoterById(state, voterId);
    if (voter == NULL) {
        if (attempt) {
            attempt->attemptCount++;
            attempt->lastAttempt = time(NULL);
            if (attempt->attemptCount >= MAX_LOGIN_ATTEMPTS) {
                attempt->isLocked = 1;
            }
        }
        strcpy(errorMsg, "Invalid Voter ID");
        return 0; // Invalid voter
    }
    
    // Check if voter is verified
    if (!voter->verified) {
        strcpy(errorMsg, "Voter not verified");
        return 0;
    }
    
    // Check if voter has already voted
    if (voter->hasVoted) {
        strcpy(errorMsg, "Voter has already cast their vote");
        return -2; // Already voted (fraud alert)
    }
    
    // Verify password
    char hashedInput[MAX_PASSWORD_LENGTH];
    hashPassword(password, hashedInput);
    
    if (strcmp(voter->password, hashedInput) != 0) {
        if (attempt) {
            attempt->attemptCount++;
            attempt->lastAttempt = time(NULL);
            if (attempt->attemptCount >= MAX_LOGIN_ATTEMPTS) {
                attempt->isLocked = 1;
                strcpy(errorMsg, "Account locked due to multiple failed attempts");
                return -1;
            }
        }
        strcpy(errorMsg, "Invalid password");
        return 0;
    }
    
    // Reset login attempts on successful login
    if (attempt) {
        attempt->attemptCount = 0;
        attempt->isLocked = 0;
    }
    
    strcpy(errorMsg, "Login successful");
    return 1; // Success
}

// Verify admin password
int verifyAdmin(const char* password) {
    return strcmp(password, ADMIN_PASSWORD) == 0;
}

// Get login attempt count for a voter
int getLoginAttemptCount(SystemState* state, const char* voterId) {
    LoginAttempt* attempt = findLoginAttempt(state, voterId);
    if (attempt) {
        return attempt->attemptCount;
    }
    return 0;
}

// Reset login attempts (admin function)
void resetLoginAttempts(SystemState* state, const char* voterId) {
    LoginAttempt* attempt = findLoginAttempt(state, voterId);
    if (attempt) {
        attempt->attemptCount = 0;
        attempt->isLocked = 0;
        printf("Login attempts reset for voter %s\n", voterId);
    }
}

// Check if voter is locked
int isVoterLocked(SystemState* state, const char* voterId) {
    LoginAttempt* attempt = findLoginAttempt(state, voterId);
    if (attempt) {
        return attempt->isLocked;
    }
    return 0;
}

// Print voter information (for debugging)
void printVoterInfo(Voter* voter) {
    printf("\n--- Voter Information ---\n");
    printf("ID: %s\n", voter->voterId);
    printf("Name: %s\n", voter->name);
    printf("Verified: %s\n", voter->verified ? "Yes" : "No");
    printf("Has Voted: %s\n", voter->hasVoted ? "Yes" : "No");
    printf("Status: %s\n", voter->isActive ? "Active" : "Inactive");
    printf("------------------------\n");
}