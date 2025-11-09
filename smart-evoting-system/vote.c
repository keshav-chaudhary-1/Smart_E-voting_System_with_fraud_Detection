// vote.c - Voting Module
// Manages candidate lists and secure vote casting

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "./structs.h"

// Initialize default candidates
void initializeCandidates(SystemState* state) {
    // Candidate 1
    strcpy(state->candidates[0].candidateId, "C001");
    strcpy(state->candidates[0].name, "Candidate A");
    strcpy(state->candidates[0].party, "Party Alpha");
    state->candidates[0].voteCount = 0;
    state->candidates[0].isActive = 1;
    
    // Candidate 2
    strcpy(state->candidates[1].candidateId, "C002");
    strcpy(state->candidates[1].name, "Candidate B");
    strcpy(state->candidates[1].party, "Party Beta");
    state->candidates[1].voteCount = 0;
    state->candidates[1].isActive = 1;
    
    // Candidate 3
    strcpy(state->candidates[2].candidateId, "C003");
    strcpy(state->candidates[2].name, "Candidate C");
    strcpy(state->candidates[2].party, "Party Gamma");
    state->candidates[2].voteCount = 0;
    state->candidates[2].isActive = 1;
    
    state->candidateCount = 3;
}

// Find candidate by ID
Candidate* findCandidateById(SystemState* state, const char* candidateId) {
    for (int i = 0; i < state->candidateCount; i++) {
        if (strcmp(state->candidates[i].candidateId, candidateId) == 0) {
            return &state->candidates[i];
        }
    }
    return NULL;
}

// Find voter by ID (helper function)
Voter* findVoter(SystemState* state, const char* voterId) {
    for (int i = 0; i < state->voterCount; i++) {
        if (strcmp(state->voters[i].voterId, voterId) == 0) {
            return &state->voters[i];
        }
    }
    return NULL;
}

// Generate encrypted vote token
void generateVoteToken(const char* voterId, const char* candidateId, char* token) {
    unsigned long hash = 5381;
    char combined[100];
    sprintf(combined, "%s-%s-%ld", voterId, candidateId, time(NULL));
    
    for (int i = 0; combined[i] != '\0'; i++) {
        hash = ((hash << 5) + hash) + combined[i];
    }
    
    sprintf(token, "%016lx%016lx%016lx%016lx", hash, hash ^ 12345, hash * 31, hash + 7777);
}

// Cast a vote
int castVote(SystemState* state, const char* voterId, const char* candidateId, char* errorMsg) {
    // Validate inputs
    if (voterId == NULL || candidateId == NULL) {
        strcpy(errorMsg, "Invalid input: Voter ID and Candidate ID required");
        return 0;
    }
    
    // Find voter
    Voter* voter = findVoter(state, voterId);
    if (voter == NULL) {
        strcpy(errorMsg, "Invalid voter ID");
        return 0;
    }
    
    // Check if voter has already voted
    if (voter->hasVoted) {
        strcpy(errorMsg, "Voter has already cast their vote");
        return -1; // Fraud alert
    }
    
    // Find candidate
    Candidate* candidate = findCandidateById(state, candidateId);
    if (candidate == NULL) {
        strcpy(errorMsg, "Invalid candidate ID");
        return 0;
    }
    
    // Check if we can store more votes
    if (state->voteCount >= MAX_VOTES) {
        strcpy(errorMsg, "Vote storage full");
        return 0;
    }
    
    // Create vote record
    VoteRecord* vote = &state->votes[state->voteCount];
    generateVoteToken(voterId, candidateId, vote->voteToken);
    strcpy(vote->candidateId, candidateId);
    vote->timestamp = time(NULL);
    vote->verified = 1;
    
    // Update vote count
    state->voteCount++;
    
    // Increment candidate vote count
    candidate->voteCount++;
    
    // Mark voter as voted
    voter->hasVoted = 1;
    voter->votedAt = time(NULL);
    
    strcpy(errorMsg, "Vote cast successfully");
    return 1; // Success
}

// Check if voter has voted
int hasVoted(SystemState* state, const char* voterId) {
    Voter* voter = findVoter(state, voterId);
    if (voter != NULL) {
        return voter->hasVoted;
    }
    return 0;
}

// Get vote count for a candidate
int getVoteCount(SystemState* state, const char* candidateId) {
    Candidate* candidate = findCandidateById(state, candidateId);
    if (candidate != NULL) {
        return candidate->voteCount;
    }
    return 0;
}

// Display all candidates
void displayCandidates(SystemState* state) {
    printf("\n=== Available Candidates ===\n");
    for (int i = 0; i < state->candidateCount; i++) {
        if (state->candidates[i].isActive) {
            printf("\n[%d] ID: %s\n", i + 1, state->candidates[i].candidateId);
            printf("    Name: %s\n", state->candidates[i].name);
            printf("    Party: %s\n", state->candidates[i].party);
        }
    }
    printf("\n=============================\n");
}

// Verify vote integrity
int verifyVoteIntegrity(SystemState* state, const char* voteToken) {
    for (int i = 0; i < state->voteCount; i++) {
        if (strcmp(state->votes[i].voteToken, voteToken) == 0) {
            return state->votes[i].verified;
        }
    }
    return 0; // Vote not found
}

// Get total votes cast
int getTotalVotes(SystemState* state) {
    return state->voteCount;
}

// Print vote record (for debugging - without revealing voter identity)
void printVoteRecord(VoteRecord* vote) {
    printf("\n--- Vote Record ---\n");
    printf("Token: %s\n", vote->voteToken);
    printf("Candidate ID: %s\n", vote->candidateId);
    printf("Timestamp: %s", ctime(&vote->timestamp));
    printf("Verified: %s\n", vote->verified ? "Yes" : "No");
    printf("-------------------\n");
}