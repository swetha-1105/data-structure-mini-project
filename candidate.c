#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define CANDIDATE_COUNT 3
#define VOTER_LIMIT 100

struct Candidate {
    int id;
    char name[50];
    int votes;
};

struct Candidate candidates[CANDIDATE_COUNT] = {
    {1, "Candidate A", 0},
    {2, "Candidate B", 0},
    {3, "Candidate C", 0}
};

int voterIDs[VOTER_LIMIT];
int totalVoters = 0;

// Function to check if voter has already voted
int hasVoted(int voterID) {
    for (int i = 0; i < totalVoters; i++) {
        if (voterIDs[i] == voterID)
            return 1;
    }
    return 0;
}

// Function to cast vote
void castVote() {
    int voterID, choice;

    printf("\nEnter your Voter ID: ");
    scanf("%d", &voterID);

    if (hasVoted(voterID)) {
        printf("You have already voted!\n");
        return;
    }

    printf("\n***** List of Candidates *****\n");
    for (int i = 0; i < CANDIDATE_COUNT; i++) {
        printf("%d. %s\n", candidates[i].id, candidates[i].name);
    }

    printf("Enter your choice (1-%d): ", CANDIDATE_COUNT);
    scanf("%d", &choice);

    if (choice < 1 || choice > CANDIDATE_COUNT) {
        printf("Invalid choice! Vote not counted.\n");
    } else {
        candidates[choice - 1].votes++;
        voterIDs[totalVoters++] = voterID;
        printf("Thank you for voting!\n");
    }
}

// Function to show vote count
void showResults() {
    printf("\n***** Voting Results *****\n");
    for (int i = 0; i < CANDIDATE_COUNT; i++) {
        printf("%s - %d votes\n", candidates[i].name, candidates[i].votes);
    }

    // Find the winner
    int maxVotes = 0;
    int winnerIndex = -1;
    for (int i = 0; i < CANDIDATE_COUNT; i++) {
        if (candidates[i].votes > maxVotes) {
            maxVotes = candidates[i].votes;
            winnerIndex = i;
        }
    }

    if (winnerIndex != -1)
        printf("\nWinner: %s 🎉\n", candidates[winnerIndex].name);
    else
        printf("\nNo votes have been cast yet.\n");
}

int main() {
    int choice;

    while (1) {
        printf("\n===== ONLINE VOTING SYSTEM =====\n");
        printf("1. Cast Vote\n");
        printf("2. View Results\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                castVote();
                break;
            case 2:
                showResults();
                break;
            case 3:
                printf("Exiting the system. Thank you!\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }

    return 0;
}