// main.c - Main Program
// Smart e-Voting System with Fraud Detection

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "./structs.h"

// External function declarations
extern void initializeVoters(SystemState* state);
extern void initializeCandidates(SystemState* state);
extern void initializeFraudDetection(SystemState* state);
extern int verifyVoter(SystemState* state, const char* voterId, const char* password, char* errorMsg);
extern int verifyAdmin(const char* password);
extern void displayCandidates(SystemState* state);
extern int castVote(SystemState* state, const char* voterId, const char* candidateId, char* errorMsg);
extern int hasVoted(SystemState* state, const char* voterId);
extern void displayResults(SystemState* state);
extern void displayTurnout(SystemState* state);
extern void generateElectionReport(SystemState* state);
extern void displayFraudAlerts(SystemState* state);
extern void getFraudStatistics(SystemState* state);
extern int checkDuplicateVote(SystemState* state, const char* voterId);

// Global system state
SystemState systemState;

// Clear input buffer
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Display main menu
void displayMainMenu() {
   // printf("\n╔════════════════════════════════════════════════╗\n");
    printf("   SMART e-VOTING SYSTEM                        \n");
    printf("   with Fraud Detection                         \n");
   // printf("╚════════════════════════════════════════════════╝\n");
    printf("\n1. Voter Login\n");
    printf("2. Admin Login\n");
    printf("3. Exit\n");
    printf("\nEnter choice: ");
}

// Display voter menu
void displayVoterMenu(const char* voterName) {
   // printf("\n╔════════════════════════════════════════════════╗\n");
    printf("   VOTER DASHBOARD                              \n");
    printf("   Welcome, %-36s\n", voterName);
   // printf("╚════════════════════════════════════════════════╝\n");
    printf("\n1. View Candidates\n");
    printf("2. Cast Vote\n");
    printf("3. Logout\n");
    printf("\nEnter choice: ");
}

// Display admin menu
void displayAdminMenu() {
   // printf("\n╔════════════════════════════════════════════════╗\n");
    printf("   ADMIN DASHBOARD                              \n");
   // printf("╚════════════════════════════════════════════════╝\n");
    printf("\n1. View Election Results\n");
    printf("2. View Voter Turnout\n");
    printf("3. Generate Full Report\n");
    printf("4. View Fraud Alerts\n");
    printf("5. View Fraud Statistics\n");
    printf("6. Logout\n");
    printf("\nEnter choice: ");
}

// Voter login flow
void voterLoginFlow() {
    char voterId[MAX_ID_LENGTH];
    char password[50];
    char errorMsg[200];
    
    printf("\n--- VOTER LOGIN ---\n");
    printf("Voter ID: ");
    scanf("%s", voterId);
    printf("Password: ");
    scanf("%s", password);
    
    int result = verifyVoter(&systemState, voterId, password, errorMsg);
    
    if (result == -1) {
        // Account locked
        printf("\n %s\n", errorMsg);
        return;
    } else if (result == -2) {
        // Already voted (fraud detected)
        printf("\n %s\n", errorMsg);
        checkDuplicateVote(&systemState, voterId);
        return;
    } else if (result == 0) {
        // Login failed
        printf("\n %s\n", errorMsg);
        return;
    }
    
    // Login successful
    printf("\n %s\n", errorMsg);
    
    // Get voter name
    char voterName[MAX_NAME_LENGTH] = "";
    for (int i = 0; i < systemState.voterCount; i++) {
        if (strcmp(systemState.voters[i].voterId, voterId) == 0) {
            strcpy(voterName, systemState.voters[i].name);
            break;
        }
    }
    
    // Voter menu loop
    int voterChoice;
    while (1) {
        displayVoterMenu(voterName);
        scanf("%d", &voterChoice);
        clearInputBuffer();
        
        switch (voterChoice) {
            case 1:
                displayCandidates(&systemState);
                break;
                
            case 2: {
                // Check if already voted
                if (hasVoted(&systemState, voterId)) {
                    printf("\n You have already cast your vote!\n");
                    break;
                }
                
                displayCandidates(&systemState);
                char candidateId[MAX_ID_LENGTH];
                printf("\nEnter Candidate ID to vote for: ");
                scanf("%s", candidateId);
                
                char voteErrorMsg[200];
                int voteResult = castVote(&systemState, voterId, candidateId, voteErrorMsg);
                
                if (voteResult == 1) {
                    printf("\n %s\n", voteErrorMsg);
                    printf("Thank you for voting!\n");
                } else if (voteResult == -1) {
                    printf("\n %s\n", voteErrorMsg);
                    checkDuplicateVote(&systemState, voterId);
                } else {
                    printf("\n %s\n", voteErrorMsg);
                }
                break;
            }
                
            case 3:
                printf("\nLogging out...\n");
                return;
                
            default:
                printf("\nInvalid choice!\n");
        }
    }
}

// Admin login flow
void adminLoginFlow() {
    char password[50];
    
    printf("\n--- ADMIN LOGIN ---\n");
    printf("Admin Password: ");
    scanf("%s", password);
    
    if (!verifyAdmin(password)) {
        printf("\n Invalid admin password!\n");
        return;
    }
    
    printf("\n Admin access granted\n");
    
    // Admin menu loop
    int adminChoice;
    while (1) {
        displayAdminMenu();
        scanf("%d", &adminChoice);
        clearInputBuffer();
        
        switch (adminChoice) {
            case 1:
                displayResults(&systemState);
                break;
                
            case 2:
                displayTurnout(&systemState);
                break;
                
            case 3:
                generateElectionReport(&systemState);
                break;
                
            case 4:
                displayFraudAlerts(&systemState);
                break;
                
            case 5:
                getFraudStatistics(&systemState);
                break;
                
            case 6:
                printf("\nLogging out...\n");
                return;
                
            default:
                printf("\n Invalid choice!\n");
        }
    }
}

// Initialize system
void initializeSystem() {
    printf("\n Initializing Smart e-Voting System...\n");
    
    systemState.voterCount = 0;
    systemState.candidateCount = 0;
    systemState.voteCount = 0;
    systemState.fraudAlertCount = 0;
    systemState.loginAttemptCount = 0;
    systemState.electionActive = 1;
    
    initializeVoters(&systemState);
    initializeCandidates(&systemState);
    initializeFraudDetection(&systemState);
    
    printf(" System initialized successfully!\n");
    printf("   - Voters registered: %d\n", systemState.voterCount);
    printf("   - Candidates registered: %d\n", systemState.candidateCount);
}

// Main function
int main() {
    // Initialize system
    initializeSystem();
    
    // Main program loop
    int mainChoice;
    while (1) {
        displayMainMenu();
        scanf("%d", &mainChoice);
        clearInputBuffer();
        
        switch (mainChoice) {
            case 1:
                voterLoginFlow();
                break;
                
            case 2:
                adminLoginFlow();
                break;
                
            case 3:
                printf("\n Thank you for using Smart e-Voting System!\n");
                printf("   Cyber Sentinels @ 2024\n\n");
                return 0;
                
            default:
                printf("\n Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}