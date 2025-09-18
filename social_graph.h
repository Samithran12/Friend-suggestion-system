#ifndef SOCIAL_GRAPH_H
#define SOCIAL_GRAPH_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define MAX_NAME 50
#define MAX_USERS 100
#define MAX_BIO 200
#define MAX_LOCATION 100
#define MAX_GROUPS 20
#define MAX_GROUP_NAME 50
#define MAX_PENDING_REQUESTS 50

// File paths for data persistence
#define DATA_DIR "social_network_data"
#define USERS_FILE "social_network_data/users.dat"
#define FRIENDSHIPS_FILE "social_network_data/friendships.dat"
#define PROFILES_FILE "social_network_data/profiles.dat"
#define GROUPS_FILE "social_network_data/groups.dat"
#define REQUESTS_FILE "social_network_data/requests.dat"

typedef enum {
    REQUEST_PENDING,
    REQUEST_ACCEPTED,
    REQUEST_REJECTED
} FriendRequestStatus;

// Friend request structure
typedef struct FriendRequest {
    char from[MAX_NAME];
    char to[MAX_NAME];
    FriendRequestStatus status;
    time_t timestamp;
} FriendRequest;

// User profile structure
typedef struct UserProfile {
    char bio[MAX_BIO];
    char location[MAX_LOCATION];
    time_t joinDate;
    int age;
} UserProfile;

// Group structure
typedef struct Group {
    char name[MAX_GROUP_NAME];
    char members[MAX_USERS][MAX_NAME];
    char admin[MAX_NAME];
    int memberCount;
    bool active;
} Group;

// Node structure for adjacency list
typedef struct Node {
    char name[MAX_NAME];
    struct Node* next;
} Node;

// User structure to store user information
typedef struct User {
    char name[MAX_NAME];
    Node* friends;  // Adjacency list
    bool active;    // Flag to mark if user is deleted
    UserProfile profile;
    FriendRequest pendingRequests[MAX_PENDING_REQUESTS];
    int pendingRequestCount;
} User;

// Graph structure
typedef struct Graph {
    User users[MAX_USERS];
    int user_count;
    Group groups[MAX_GROUPS];
    int group_count;
} Graph;

// Function declarations
// Core functionality
Graph* createGraph();
void destroyGraph(Graph* graph);
int addUser(Graph* graph, const char* name);
bool removeUser(Graph* graph, const char* name);
bool addFriendship(Graph* graph, const char* user1, const char* user2);
bool removeFriendship(Graph* graph, const char* user1, const char* user2);
void findMutualFriends(Graph* graph, const char* user1, const char* user2);
void recommendPeopleYouMayKnow(Graph* graph, const char* username);
void shortestPathBFS(Graph* graph, const char* start, const char* end);
void findCliques(Graph* graph);

// New profile management functions
bool updateUserProfile(Graph* graph, const char* username, UserProfile* newProfile);
void displayUserProfile(Graph* graph, const char* username);

// Friend request system
bool sendFriendRequest(Graph* graph, const char* from, const char* to);
bool respondToFriendRequest(Graph* graph, const char* from, const char* to, bool accept);
void displayPendingRequests(Graph* graph, const char* username);

// Group management
int createGroup(Graph* graph, const char* groupName, const char* admin);
bool addUserToGroup(Graph* graph, const char* groupName, const char* username);
bool removeUserFromGroup(Graph* graph, const char* groupName, const char* username);
void displayGroupMembers(Graph* graph, const char* groupName);
void listUserGroups(Graph* graph, const char* username);

// Network statistics
void displayNetworkStats(Graph* graph);
void displayUserStats(Graph* graph, const char* username);
void displayPopularUsers(Graph* graph);
void visualizeFriendNetwork(Graph* graph, const char* username);

// Data persistence
bool saveGraphToFiles(Graph* graph);
bool loadGraphFromFiles(Graph* graph);
bool ensureDataDirectory();
bool clearAllData();

// Command processing
void processCommand(Graph* graph, char* command);

#endif // SOCIAL_GRAPH_H
