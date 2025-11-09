// results.c - Results Module
// Counts and displays election results

#include <stdio.h>
#include <string.h>
#include "./structs.h"

// Calculate election results
void calculateResults(SystemState* state, ElectionResult results[], int* resultCount) {
    *resultCount = 0;
    int totalVotes = state->voteCount;
    
    for (int i = 0; i < state->candidateCount; i++) {
        if (state->candidates[i].isActive) {
            ElectionResult* result = &results[*resultCount];
            
            strcpy(result->candidateId, state->candidates[i].candidateId);
            strcpy(result->candidateName, state->candidates[i].name);
            strcpy(result->party, state->candidates[i].party);
            result->votes = state->candidates[i].voteCount;
            
            // Calculate percentage
            if (totalVotes > 0) {
                result->percentage = ((float)result->votes / totalVotes) * 100.0;
            } else {
                result->percentage = 0.0;
            }
            
            (*resultCount)++;
        }
    }
    
    // Sort results by votes (descending) using bubble sort
    for (int i = 0; i < *resultCount - 1; i++) {
        for (int j = 0; j < *resultCount - i - 1; j++) {
            if (results[j].votes < results[j + 1].votes) {
                ElectionResult temp = results[j];
                results[j] = results[j + 1];
                results[j + 1] = temp;
            }
        }
    }
}

// Get voter turnout statistics
void getVoterTurnout(SystemState* state, int* totalVoters, int* votedCount, 
                     int* notVotedCount, float* turnoutPercentage) {
    *totalVoters = state->voterCount;
    *votedCount = 0;
    
    for (int i = 0; i < state->voterCount; i++) {
        if (state->voters[i].hasVoted) {
            (*votedCount)++;
        }
    }
    
    *notVotedCount = *totalVoters - *votedCount;
    
    if (*totalVoters > 0) {
        *turnoutPercentage = ((float)*votedCount / *totalVoters) * 100.0;
    } else {
        *turnoutPercentage = 0.0;
    }
}

// Display election results
void displayResults(SystemState* state) {
    ElectionResult results[MAX_CANDIDATES];
    int resultCount;
    
    calculateResults(state, results, &resultCount);
    
    //printf("\n╔════════════════════════════════════════════════╗\n");
    printf("          ELECTION RESULTS                      \n");
    //printf("╚════════════════════════════════════════════════╝\n");
    
    if (resultCount == 0) {
        printf("\nNo votes cast yet.\n");
        return;
    }
    
    printf("\nTotal Votes Cast: %d\n", state->voteCount);
    printf("\n%-5s %-20s %-20s %-10s %-10s\n", "Rank", "Candidate", "Party", "Votes", "Percentage");
    //printf("────────────────────────────────────────────────────────────────────\n");
    
    for (int i = 0; i < resultCount; i++) {
        printf("%-5d %-20s %-20s %-10d %.2f%%\n", 
               i + 1, 
               results[i].candidateName,
               results[i].party,
               results[i].votes,
               results[i].percentage);
    }
    
    // Display winner
    if (results[0].votes > 0) {
        printf("\n WINNER: %s (%s) with %d votes (%.2f%%)\n",
               results[0].candidateName,
               results[0].party,
               results[0].votes,
               results[0].percentage);
    }
}

// Display voter turnout statistics
void displayTurnout(SystemState* state) {
    int totalVoters, votedCount, notVotedCount;
    float turnoutPercentage;
    
    getVoterTurnout(state, &totalVoters, &votedCount, &notVotedCount, &turnoutPercentage);
    
   // printf("\n╔════════════════════════════════════════════════╗\n");
    printf("         VOTER TURNOUT STATISTICS             \n");
    //printf("╚════════════════════════════════════════════════╝\n");
    
    printf("\nTotal Registered Voters: %d\n", totalVoters);
    printf("Voters Who Cast Ballots: %d\n", votedCount);
    printf("Voters Who Did Not Vote: %d\n", notVotedCount);
    printf("Voter Turnout: %.2f%%\n", turnoutPercentage);
}

// Generate comprehensive election report
void generateElectionReport(SystemState* state) {
    ElectionResult results[MAX_CANDIDATES];
    int resultCount;
    int totalVoters, votedCount, notVotedCount;
    float turnoutPercentage;
    
    printf("\n");
    //printf("╔══════════════════════════════════════════════════════════╗\n");
    printf("        COMPREHENSIVE ELECTION REPORT                    \n");
    //printf("╚══════════════════════════════════════════════════════════╝\n");
    
    // Election Summary
    printf("\n=== ELECTION SUMMARY ===\n");
    getVoterTurnout(state, &totalVoters, &votedCount, &notVotedCount, &turnoutPercentage);
    
    printf("Total Registered Voters: %d\n", totalVoters);
    printf("Total Votes Cast: %d\n", state->voteCount);
    printf("Voter Turnout: %.2f%%\n", turnoutPercentage);
    printf("Total Candidates: %d\n", state->candidateCount);
    
    // Results
    calculateResults(state, results, &resultCount);
    
    printf("\n=== DETAILED RESULTS ===\n");
    printf("%-5s %-20s %-20s %-10s %-12s\n", 
           "Rank", "Candidate", "Party", "Votes", "Percentage");
   // printf("───────────────────────────────────────────────────────────────────\n");
    
    for (int i = 0; i < resultCount; i++) {
        printf("%-5d %-20s %-20s %-10d %.2f%%\n",
               i + 1,
               results[i].candidateName,
               results[i].party,
               results[i].votes,
               results[i].percentage);
    }
    
    // Winner
    if (resultCount > 0 && results[0].votes > 0) {
        printf("\n=== WINNER ===\n");
        printf(" %s (%s)\n", results[0].candidateName, results[0].party);
        printf("   Votes: %d (%.2f%%)\n", results[0].votes, results[0].percentage);
    }
    
    // Voter Breakdown
    printf("\n=== VOTER BREAKDOWN ===\n");
    printf("Voted: %d\n", votedCount);
    printf("Not Voted: %d\n", notVotedCount);
    
    int verifiedCount = 0;
    for (int i = 0; i < state->voterCount; i++) {
        if (state->voters[i].verified) verifiedCount++;
    }
    printf("Verified Voters: %d\n", verifiedCount);
    printf("Unverified Voters: %d\n", totalVoters - verifiedCount);
    
    // Fraud Alerts Summary
    printf("\n=== FRAUD DETECTION SUMMARY ===\n");
    printf("Total Fraud Alerts: %d\n", state->fraudAlertCount);
    
    int unresolvedAlerts = 0;
    for (int i = 0; i < state->fraudAlertCount; i++) {
        if (!state->fraudAlerts[i].resolved) unresolvedAlerts++;
    }
    printf("Unresolved Alerts: %d\n", unresolvedAlerts);
    printf("Resolved Alerts: %d\n", state->fraudAlertCount - unresolvedAlerts);
    
   // printf("\n══════════════════════════════════════════════════════════\n");
}

// Get results for specific candidate
void getResultsByCandidate(SystemState* state, const char* candidateId) {
    Candidate* candidate = NULL;
    
    for (int i = 0; i < state->candidateCount; i++) {
        if (strcmp(state->candidates[i].candidateId, candidateId) == 0) {
            candidate = &state->candidates[i];
            break;
        }
    }
    
    if (candidate == NULL) {
        printf("\nCandidate %s not found.\n", candidateId);
        return;
    }
    
    float percentage = 0.0;
    if (state->voteCount > 0) {
        percentage = ((float)candidate->voteCount / state->voteCount) * 100.0;
    }
    
    printf("\n=== Candidate Results ===\n");
    printf("Candidate: %s\n", candidate->name);
    printf("Party: %s\n", candidate->party);
    printf("Votes Received: %d\n", candidate->voteCount);
    printf("Percentage: %.2f%%\n", percentage);
    printf("Total Votes Cast: %d\n", state->voteCount);
    printf("=========================\n");
}

// Check if results are available
int areResultsAvailable(SystemState* state) {
    return state->voteCount > 0;
}

// Export results to file
void exportResultsToFile(SystemState* state, const char* filename) {
    FILE* file = fopen(filename, "w");
    if (file == NULL) {
        printf("\nError: Could not create file %s\n", filename);
        return;
    }
    
    ElectionResult results[MAX_CANDIDATES];
    int resultCount;
    
    calculateResults(state, results, &resultCount);
    
    fprintf(file, "ELECTION RESULTS REPORT\n");
    fprintf(file, "========================\n\n");
    fprintf(file, "Total Votes Cast: %d\n\n", state->voteCount);
    
    fprintf(file, "Rank,Candidate,Party,Votes,Percentage\n");
    for (int i = 0; i < resultCount; i++) {
        fprintf(file, "%d,%s,%s,%d,%.2f%%\n",
                i + 1,
                results[i].candidateName,
                results[i].party,
                results[i].votes,
                results[i].percentage);
    }
    
    if (resultCount > 0 && results[0].votes > 0) {
        fprintf(file, "\nWINNER: %s (%s) - %d votes (%.2f%%)\n",
                results[0].candidateName,
                results[0].party,
                results[0].votes,
                results[0].percentage);
    }
    
    fclose(file);
    printf("\nResults exported to %s\n", filename);
}