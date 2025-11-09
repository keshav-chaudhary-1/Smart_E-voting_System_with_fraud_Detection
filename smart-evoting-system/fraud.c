// fraud.c - Fraud Detection Module
// Checks for repeated logins, duplicate votes, and invalid voter IDs

#include <stdio.h>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include "./structs.h"

// Fraud type constants
#define FRAUD_DUPLICATE_VOTE "Duplicate Vote Attempt"
#define FRAUD_MULTIPLE_LOGIN "Multiple Failed Login Attempts"
#define FRAUD_INVALID_VOTER "Invalid Voter ID Access"
#define FRAUD_SUSPICIOUS "Suspicious Activity Detected"

// Initialize fraud detection system
void initializeFraudDetection(SystemState* state) {
    state->fraudAlertCount = 0;
}

// Generate unique alert ID
void generateAlertId(char* alertId) {
    sprintf(alertId, "FRAUD_%ld_%d", time(NULL), rand() % 10000);
}

// Log a fraud alert
void logFraudAlert(SystemState* state, const char* type, const char* voterId, int severity) {
    if (state->fraudAlertCount >= MAX_FRAUD_ALERTS) {
        printf("[WARNING] Fraud alert storage full. Cannot log new alert.\n");
        return;
    }
    
    FraudAlert* alert = &state->fraudAlerts[state->fraudAlertCount];
    
    generateAlertId(alert->alertId);
    strcpy(alert->type, type);
    strcpy(alert->voterId, voterId);
    alert->timestamp = time(NULL);
    alert->severity = severity; // 1=low, 2=medium, 3=high
    alert->resolved = 0;
    strcpy(alert->notes, "");
    
    state->fraudAlertCount++;
    
    printf("\n[FRAUD ALERT] %s - Voter: %s (Severity: %d)\n", type, voterId, severity);
}

// Check for duplicate vote attempt
int checkDuplicateVote(SystemState* state, const char* voterId) {
    for (int i = 0; i < state->voterCount; i++) {
        if (strcmp(state->voters[i].voterId, voterId) == 0) {
            if (state->voters[i].hasVoted) {
                // Log fraud alert
                logFraudAlert(state, FRAUD_DUPLICATE_VOTE, voterId, 3); // High severity
                return 1; // Fraud detected
            }
        }
    }
    return 0; // No fraud
}

// Check for multiple failed login attempts
int checkLoginAttempts(SystemState* state, const char* voterId) {
    for (int i = 0; i < state->loginAttemptCount; i++) {
        if (strcmp(state->loginAttempts[i].voterId, voterId) == 0) {
            if (state->loginAttempts[i].attemptCount >= 3) {
                // Log fraud alert if not already locked
                if (!state->loginAttempts[i].isLocked) {
                    logFraudAlert(state, FRAUD_MULTIPLE_LOGIN, voterId, 3); // High severity
                }
                return 1; // Fraud detected
            }
        }
    }
    return 0; // No fraud
}

// Check for invalid voter ID attempt
int checkInvalidVoterAttempt(SystemState* state, const char* voterId) {
    int found = 0;
    for (int i = 0; i < state->voterCount; i++) {
        if (strcmp(state->voters[i].voterId, voterId) == 0) {
            found = 1;
            break;
        }
    }
    
    if (!found) {
        // Log fraud alert
        logFraudAlert(state, FRAUD_INVALID_VOTER, voterId, 2); // Medium severity
        return 1; // Fraud detected
    }
    
    return 0; // No fraud
}

// Check for suspicious activity patterns
int checkSuspiciousActivity(SystemState* state, const char* voterId) {
    int recentAlerts = 0;
    time_t currentTime = time(NULL);
    time_t oneHourAgo = currentTime - 3600; // 1 hour in seconds
    
    // Count recent alerts for this voter
    for (int i = 0; i < state->fraudAlertCount; i++) {
        if (strcmp(state->fraudAlerts[i].voterId, voterId) == 0) {
            if (state->fraudAlerts[i].timestamp > oneHourAgo) {
                recentAlerts++;
            }
        }
    }
    
    // If 3 or more alerts in the last hour, flag as suspicious
    if (recentAlerts >= 3) {
        logFraudAlert(state, FRAUD_SUSPICIOUS, voterId, 3); // High severity
        return 1; // Suspicious activity detected
    }
    
    return 0; // No suspicious activity
}

// Get fraud statistics
void getFraudStatistics(SystemState* state) {
    int totalAlerts = state->fraudAlertCount;
    int resolvedAlerts = 0;
    int highSeverity = 0, mediumSeverity = 0, lowSeverity = 0;
    int duplicateVotes = 0, multipleLogins = 0, invalidVoters = 0, suspicious = 0;
    
    for (int i = 0; i < state->fraudAlertCount; i++) {
        FraudAlert* alert = &state->fraudAlerts[i];
        
        if (alert->resolved) resolvedAlerts++;
        
        if (alert->severity == 3) highSeverity++;
        else if (alert->severity == 2) mediumSeverity++;
        else lowSeverity++;
        
        if (strcmp(alert->type, FRAUD_DUPLICATE_VOTE) == 0) duplicateVotes++;
        else if (strcmp(alert->type, FRAUD_MULTIPLE_LOGIN) == 0) multipleLogins++;
        else if (strcmp(alert->type, FRAUD_INVALID_VOTER) == 0) invalidVoters++;
        else if (strcmp(alert->type, FRAUD_SUSPICIOUS) == 0) suspicious++;
    }
    
    printf("\n=== Fraud Detection Statistics ===\n");
    printf("Total Alerts: %d\n", totalAlerts);
    printf("Resolved: %d | Unresolved: %d\n", resolvedAlerts, totalAlerts - resolvedAlerts);
    printf("\nBy Severity:\n");
    printf("  High: %d | Medium: %d | Low: %d\n", highSeverity, mediumSeverity, lowSeverity);
    printf("\nBy Type:\n");
    printf("  Duplicate Votes: %d\n", duplicateVotes);
    printf("  Multiple Login Attempts: %d\n", multipleLogins);
    printf("  Invalid Voter IDs: %d\n", invalidVoters);
    printf("  Suspicious Activity: %d\n", suspicious);
    printf("===================================\n");
}

// Display all fraud alerts
void displayFraudAlerts(SystemState* state) {
    printf("\n=== Fraud Alerts ===\n");
    
    if (state->fraudAlertCount == 0) {
        printf("No fraud alerts detected.\n");
    } else {
        for (int i = 0; i < state->fraudAlertCount; i++) {
            FraudAlert* alert = &state->fraudAlerts[i];
            printf("\n[%d] Alert ID: %s\n", i + 1, alert->alertId);
            printf("    Type: %s\n", alert->type);
            printf("    Voter ID: %s\n", alert->voterId);
            printf("    Severity: %s\n", 
                   alert->severity == 3 ? "HIGH" : 
                   alert->severity == 2 ? "MEDIUM" : "LOW");
            printf("    Time: %s", ctime(&alert->timestamp));
            printf("    Status: %s\n", alert->resolved ? "RESOLVED" : "UNRESOLVED");
            if (strlen(alert->notes) > 0) {
                printf("    Notes: %s\n", alert->notes);
            }
        }
    }
    
    printf("====================\n");
}

// Resolve a fraud alert
int resolveFraudAlert(SystemState* state, const char* alertId, const char* notes) {
    for (int i = 0; i < state->fraudAlertCount; i++) {
        if (strcmp(state->fraudAlerts[i].alertId, alertId) == 0) {
            state->fraudAlerts[i].resolved = 1;
            strcpy(state->fraudAlerts[i].notes, notes);
            printf("\nAlert %s has been resolved.\n", alertId);
            return 1; // Success
        }
    }
    
    printf("\nAlert %s not found.\n", alertId);
    return 0; // Alert not found
}

// Get unresolved alert count
int getUnresolvedAlertCount(SystemState* state) {
    int count = 0;
    for (int i = 0; i < state->fraudAlertCount; i++) {
        if (!state->fraudAlerts[i].resolved) {
            count++;
        }
    }
    return count;
}

// Clear old alerts (older than specified days)
void clearOldAlerts(SystemState* state, int daysOld) {
    time_t currentTime = time(NULL);
    time_t cutoffTime = currentTime - (daysOld * 24 * 3600);
    
    int newCount = 0;
    FraudAlert tempAlerts[MAX_FRAUD_ALERTS];
    
    for (int i = 0; i < state->fraudAlertCount; i++) {
        if (state->fraudAlerts[i].timestamp > cutoffTime) {
            tempAlerts[newCount++] = state->fraudAlerts[i];
        }
    }
    
    // Copy back
    for (int i = 0; i < newCount; i++) {
        state->fraudAlerts[i] = tempAlerts[i];
    }
    
    int removed = state->fraudAlertCount - newCount;
    state->fraudAlertCount = newCount;
    
    printf("\nCleared %d old alerts (older than %d days).\n", removed, daysOld);
}