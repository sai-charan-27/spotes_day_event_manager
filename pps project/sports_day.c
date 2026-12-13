#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_HOUSES       10
#define MAX_EVENTS       20
#define MAX_PARTICIPANTS 300
#define NAME_LEN         50

typedef struct {
    char name[NAME_LEN];
    int gold, silver, bronze;
} House;

typedef struct {
    char name[NAME_LEN];
    int resultsEntered;   
    int winner[3];
} Event;

typedef struct {
    char name[NAME_LEN];
    int house;            
    int event;            
} Participant;

House       houses[MAX_HOUSES];
Event       events[MAX_EVENTS];
Participant participants[MAX_PARTICIPANTS];
int houseCount = 0, eventCount = 0, participantCount = 0;



void readLine(const char *prompt, char *buf, int size)
{
    for (;;) {
        printf("%s", prompt);
        if (fgets(buf, size, stdin) == NULL) {      
            printf("\nInput ended. Exiting.\n");
            exit(0);
        }
        buf[strcspn(buf, "\n")] = '\0';
        if (buf[0] != '\0')
            return;
        printf("  Input cannot be empty.\n");
    }
}

int readInt(const char *prompt, int min, int max)
{
    char line[64];
    int value;
    for (;;) {
        printf("%s", prompt);
        if (fgets(line, sizeof line, stdin) == NULL) {
            printf("\nInput ended. Exiting.\n");
            exit(0);
        }
        if (sscanf(line, "%d", &value) == 1 && value >= min && value <= max)
            return value;
        printf("  Enter a number between %d and %d.\n", min, max);
    }
}



void listHouses(void)
{
    printf("\nHouses:\n");
    for (int i = 0; i < houseCount; i++)
        printf("  %d. %s\n", i + 1, houses[i].name);
}

void listEvents(void)
{
    printf("\nEvents:\n");
    for (int i = 0; i < eventCount; i++)
        printf("  %d. %s%s\n", i + 1, events[i].name,
               events[i].resultsEntered ? "  [results entered]" : "");
}



void addHouse(void)
{
    if (houseCount >= MAX_HOUSES) {
        printf("Maximum number of houses (%d) reached.\n", MAX_HOUSES);
        return;
    }
    char name[NAME_LEN];
    readLine("Enter house name: ", name, sizeof name);
    for (int i = 0; i < houseCount; i++)
        if (strcmp(houses[i].name, name) == 0) {
            printf("House already exists.\n");
            return;
        }
    strcpy(houses[houseCount].name, name);
    houses[houseCount].gold = houses[houseCount].silver = houses[houseCount].bronze = 0;
    houseCount++;
    printf("House '%s' added.\n", name);
}

void addEvent(void)
{
    if (eventCount >= MAX_EVENTS) {
        printf("Maximum number of events (%d) reached.\n", MAX_EVENTS);
        return;
    }
    char name[NAME_LEN];
    readLine("Enter event name: ", name, sizeof name);
    for (int i = 0; i < eventCount; i++)
        if (strcmp(events[i].name, name) == 0) {
            printf("Event already exists.\n");
            return;
        }
    strcpy(events[eventCount].name, name);
    events[eventCount].resultsEntered = 0;
    events[eventCount].winner[0] = events[eventCount].winner[1] = events[eventCount].winner[2] = -1;
    eventCount++;
    printf("Event '%s' added.\n", name);
}



void registerParticipant(void)
{
    if (houseCount == 0 || eventCount == 0) {
        printf("Add at least one house and one event first.\n");
        return;
    }
    if (participantCount >= MAX_PARTICIPANTS) {
        printf("Participant limit (%d) reached.\n", MAX_PARTICIPANTS);
        return;
    }
    char name[NAME_LEN];
    readLine("Participant name: ", name, sizeof name);

    listHouses();
    int h = readInt("Choose house number: ", 1, houseCount) - 1;
    listEvents();
    int e = readInt("Choose event number: ", 1, eventCount) - 1;

    
    for (int i = 0; i < participantCount; i++)
        if (participants[i].event == e && participants[i].house == h &&
            strcmp(participants[i].name, name) == 0) {
            printf("%s is already registered for %s.\n", name, events[e].name);
            return;
        }

    strcpy(participants[participantCount].name, name);
    participants[participantCount].house = h;
    participants[participantCount].event = e;
    participantCount++;
    printf("Registered %s (%s) for %s. Participant ID: %d\n",
           name, houses[h].name, events[e].name, participantCount);
}



void removeMedals(int e)   
{
    for (int p = 0; p < 3; p++) {
        int id = events[e].winner[p];
        if (id < 0) continue;
        House *hs = &houses[participants[id].house];
        if (p == 0) hs->gold--;
        else if (p == 1) hs->silver--;
        else hs->bronze--;
        events[e].winner[p] = -1;
    }
    events[e].resultsEntered = 0;
}

void enterPositions(void)
{
    if (eventCount == 0) {
        printf("No events available.\n");
        return;
    }
    listEvents();
    int e = readInt("Choose event number: ", 1, eventCount) - 1;


    int ids[MAX_PARTICIPANTS], n = 0;
    for (int i = 0; i < participantCount; i++)
        if (participants[i].event == e)
            ids[n++] = i;

    if (n == 0) {
        printf("No participants registered for %s.\n", events[e].name);
        return;
    }

    if (events[e].resultsEntered) {
        printf("Results already entered for %s. Re-entering will replace them.\n", events[e].name);
        int ok = readInt("Continue? (1 = yes, 0 = no): ", 0, 1);
        if (!ok) return;
        removeMedals(e);
    }

    printf("\nParticipants in %s:\n", events[e].name);
    for (int i = 0; i < n; i++)
        printf("  ID %d: %s (%s)\n", ids[i] + 1, participants[ids[i]].name,
               houses[participants[ids[i]].house].name);

    int places = (n < 3) ? n : 3;
    const char *label[3] = {"1st (Gold)", "2nd (Silver)", "3rd (Bronze)"};
    int chosen[3] = {-1, -1, -1};

    for (int p = 0; p < places; p++) {
        for (;;) {
            char prompt[64];
            snprintf(prompt, sizeof prompt, "Enter participant ID for %s: ", label[p]);
            int id = readInt(prompt, 1, participantCount) - 1;

            if (participants[id].event != e) {
                printf("  That participant is not in %s.\n", events[e].name);
                continue;
            }
            int dup = 0;
            for (int q = 0; q < p; q++)
                if (chosen[q] == id) dup = 1;
            if (dup) {
                printf("  That participant already has a position.\n");
                continue;
            }
            chosen[p] = id;
            break;
        }
    }

    for (int p = 0; p < places; p++) {
        events[e].winner[p] = chosen[p];
        House *hs = &houses[participants[chosen[p]].house];
        if (p == 0) hs->gold++;
        else if (p == 1) hs->silver++;
        else hs->bronze++;
    }
    events[e].resultsEntered = 1;
    printf("Results saved for %s.\n", events[e].name);
}


int points(const House *h) { return h->gold * 5 + h->silver * 3 + h->bronze; }

/* returns >0 if a ranks above b */
int better(const House *a, const House *b)
{
    if (a->gold != b->gold)     return a->gold - b->gold;
    if (a->silver != b->silver) return a->silver - b->silver;
    return a->bronze - b->bronze;
}

void showTally(void)
{
    if (houseCount == 0) {
        printf("No houses added.\n");
        return;
    }

    int order[MAX_HOUSES];
    for (int i = 0; i < houseCount; i++) order[i] = i;

    /* bubble sort, best house first */
    for (int i = 0; i < houseCount - 1; i++)
        for (int j = 0; j < houseCount - 1 - i; j++)
            if (better(&houses[order[j]], &houses[order[j + 1]]) < 0) {
                int t = order[j]; order[j] = order[j + 1]; order[j + 1] = t;
            }

    printf("\n=========== MEDAL TALLY ===========\n");
    printf("%-4s %-20s %5s %7s %7s %6s %6s\n",
           "Rank", "House", "Gold", "Silver", "Bronze", "Total", "Pts");
    printf("---------------------------------------------------------------\n");
    int rank = 1;
    for (int i = 0; i < houseCount; i++) {
        House *h = &houses[order[i]];
        if (i > 0 && better(h, &houses[order[i - 1]]) != 0)
            rank = i + 1;                      /* equal houses share a rank */
        printf("%-4d %-20s %5d %7d %7d %6d %6d\n", rank, h->name,
               h->gold, h->silver, h->bronze,
               h->gold + h->silver + h->bronze, points(h));
    }
    printf("---------------------------------------------------------------\n");

    House *top = &houses[order[0]];
    if (top->gold + top->silver + top->bronze == 0) {
        printf("No medals awarded yet, so there is no champion.\n");
        return;
    }

    /* check for a tie at the top */
    int tied = 0;
    for (int i = 1; i < houseCount; i++)
        if (better(&houses[order[i]], top) == 0) tied++;

    if (tied == 0) {
        printf("CHAMPION HOUSE: %s\n", top->name);
    } else {
        printf("TIE for champion house between: ");
        for (int i = 0; i <= tied; i++)
            printf("%s%s", houses[order[i]].name, (i < tied) ? ", " : "\n");
    }
}



void printWinners(void)
{
    if (eventCount == 0) {
        printf("No events available.\n");
        return;
    }
    const char *label[3] = {"Gold  ", "Silver", "Bronze"};

    printf("\n=========== WINNERS LIST ===========\n");
    for (int e = 0; e < eventCount; e++) {
        printf("\n%s\n", events[e].name);
        if (!events[e].resultsEntered) {
            printf("  Results not entered yet.\n");
            continue;
        }
        for (int p = 0; p < 3; p++) {
            int id = events[e].winner[p];
            if (id < 0) continue;
            printf("  %s : %s (%s)\n", label[p], participants[id].name,
                   houses[participants[id].house].name);
        }
    }
}

   

int main(void)
{
    for (;;) {
        printf("\n===== SPORTS DAY EVENT MANAGER =====\n");
        printf("1. Add house\n");
        printf("2. Add event\n");
        printf("3. Register participant\n");
        printf("4. Enter positions for an event\n");
        printf("5. Show medal tally and champion house\n");
        printf("6. Print winners list of each event\n");
        printf("0. Exit\n");

        int choice = readInt("Enter choice: ", 0, 6);
        switch (choice) {
            case 1: addHouse();            break;
            case 2: addEvent();            break;
            case 3: registerParticipant(); break;
            case 4: enterPositions();      break;
            case 5: showTally();           break;
            case 6: printWinners();        break;
            case 0: printf("Goodbye!\n");  return 0;
        }
    }
}