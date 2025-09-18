#include "social_graph.h"

// Helper function to find user index by name
static int findUserIndex(Graph* graph, const char* name) {
    for (int i = 0; i < graph->user_count; i++) {
        if (graph->users[i].active && strcmp(graph->users[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Create a new graph
Graph* createGraph() {
    Graph* graph = (Graph*)malloc(sizeof(Graph));
    if (graph == NULL) {
        return NULL;
    }
    graph->user_count = 0;
    graph->group_count = 0;
    memset(graph->users, 0, sizeof(User) * MAX_USERS);
    memset(graph->groups, 0, sizeof(Group) * MAX_GROUPS);
    return graph;
}

// Update user profile
bool updateUserProfile(Graph* graph, const char* username, UserProfile* newProfile) {
    int index = findUserIndex(graph, username);
    if (index == -1) return false;
    
    graph->users[index].profile = *newProfile;
    return true;
}

// Display user profile
void displayUserProfile(Graph* graph, const char* username) {
    int index = findUserIndex(graph, username);
    if (index == -1) {
        printf("User not found.\n");
        return;
    }
    
    User* user = &graph->users[index];
    UserProfile* profile = &user->profile;
    
    printf("\n=== Profile: %s ===\n", username);
    printf("Bio: %s\n", profile->bio[0] ? profile->bio : "No bio set");
    printf("Location: %s\n", profile->location[0] ? profile->location : "No location set");
    printf("Age: %d\n", profile->age);
    printf("Join Date: %s", ctime(&profile->joinDate));
    
    // Count friends
    int friendCount = 0;
    Node* current = user->friends;
    while (current != NULL) {
        friendCount++;
        current = current->next;
    }
    printf("Friend Count: %d\n", friendCount);
    
    // Display pending friend requests
    if (user->pendingRequestCount > 0) {
        printf("\nPending Friend Requests: %d\n", user->pendingRequestCount);
    }
}

// Add a new user to the graph
int addUser(Graph* graph, const char* name) {
    if (graph->user_count >= MAX_USERS || findUserIndex(graph, name) != -1) {
        return -1;
    }
    
    strcpy(graph->users[graph->user_count].name, name);
    graph->users[graph->user_count].friends = NULL;
    graph->users[graph->user_count].active = true;
    return graph->user_count++;
}

// Remove a user from the graph
bool removeUser(Graph* graph, const char* name) {
    int index = findUserIndex(graph, name);
    if (index == -1) return false;

    // Free the adjacency list
    Node* current = graph->users[index].friends;
    while (current != NULL) {
        Node* temp = current;
        current = current->next;
        free(temp);
    }

    // Mark user as inactive
    graph->users[index].active = false;
    graph->users[index].friends = NULL;
    
    // Remove this user from others' friend lists
    for (int i = 0; i < graph->user_count; i++) {
        if (!graph->users[i].active) continue;
        
        Node* prev = NULL;
        current = graph->users[i].friends;
        
        while (current != NULL) {
            if (strcmp(current->name, name) == 0) {
                if (prev == NULL) {
                    graph->users[i].friends = current->next;
                } else {
                    prev->next = current->next;
                }
                free(current);
                break;
            }
            prev = current;
            current = current->next;
        }
    }
    
    return true;
}

// Add a friendship between two users
bool addFriendship(Graph* graph, const char* user1, const char* user2) {
    int index1 = findUserIndex(graph, user1);
    int index2 = findUserIndex(graph, user2);
    
    if (index1 == -1 || index2 == -1 || index1 == index2) {
        return false;
    }

    // Check if friendship already exists
    Node* current = graph->users[index1].friends;
    while (current != NULL) {
        if (strcmp(current->name, user2) == 0) {
            return false;
        }
        current = current->next;
    }

    // Add user2 to user1's friend list
    Node* newNode1 = (Node*)malloc(sizeof(Node));
    strcpy(newNode1->name, user2);
    newNode1->next = graph->users[index1].friends;
    graph->users[index1].friends = newNode1;

    // Add user1 to user2's friend list
    Node* newNode2 = (Node*)malloc(sizeof(Node));
    strcpy(newNode2->name, user1);
    newNode2->next = graph->users[index2].friends;
    graph->users[index2].friends = newNode2;

    return true;
}

// Remove a friendship between two users
bool removeFriendship(Graph* graph, const char* user1, const char* user2) {
    int index1 = findUserIndex(graph, user1);
    int index2 = findUserIndex(graph, user2);
    
    if (index1 == -1 || index2 == -1) {
        return false;
    }

    bool success = false;

    // Remove user2 from user1's friend list
    Node* prev = NULL;
    Node* current = graph->users[index1].friends;
    while (current != NULL) {
        if (strcmp(current->name, user2) == 0) {
            if (prev == NULL) {
                graph->users[index1].friends = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            success = true;
            break;
        }
        prev = current;
        current = current->next;
    }

    // Remove user1 from user2's friend list
    prev = NULL;
    current = graph->users[index2].friends;
    while (current != NULL) {
        if (strcmp(current->name, user1) == 0) {
            if (prev == NULL) {
                graph->users[index2].friends = current->next;
            } else {
                prev->next = current->next;
            }
            free(current);
            success = true;
            break;
        }
        prev = current;
        current = current->next;
    }

    return success;
}

// Find mutual friends between two users
void findMutualFriends(Graph* graph, const char* user1, const char* user2) {
    int index1 = findUserIndex(graph, user1);
    int index2 = findUserIndex(graph, user2);
    
    if (index1 == -1 || index2 == -1) {
        printf("One or both users not found.\n");
        return;
    }

    // First, collect mutual friends in an array
    char mutuals[MAX_USERS][MAX_NAME];
    int mutualCount = 0;

    Node* friends1 = graph->users[index1].friends;
    while (friends1 != NULL) {
        Node* friends2 = graph->users[index2].friends;
        while (friends2 != NULL) {
            if (strcmp(friends1->name, friends2->name) == 0) {
                strcpy(mutuals[mutualCount++], friends1->name);
                break;
            }
            friends2 = friends2->next;
        }
        friends1 = friends1->next;
    }

    // Print text representation
    printf("\nMutual friends of %s and %s: %s\n", 
           user1, user2, 
           mutualCount > 0 ? "" : "None");
    
    if (mutualCount > 0) {
        for (int i = 0; i < mutualCount; i++) {
            printf("%s%s", i > 0 ? ", " : "", mutuals[i]);
        }
        printf("\n\n");

        // Print visual representation
        printf("Graph Representation:\n\n");
        
        // Calculate spacing for centering
        int maxLen = strlen(user1);
        if (strlen(user2) > maxLen) maxLen = strlen(user2);
        for (int i = 0; i < mutualCount; i++) {
            if (strlen(mutuals[i]) > maxLen) maxLen = strlen(mutuals[i]);
        }
        
        // Print first user
        printf("%*s%s\n", (maxLen + 2), "", user1);
        
        // Print connections to mutual friends
        for (int i = 0; i < mutualCount; i++) {
            // Print left connection
            printf("%*s│\n", (maxLen + 2), "");
            printf("%*s├─── %s ───┤\n", (maxLen + 2), "", mutuals[i]);
            printf("%*s│\n", (maxLen + 2), "");
        }
        
        // Print second user
        printf("%*s%s\n", (maxLen + 2), "", user2);
    }
    printf("\n");
}

// Helper function to count mutual friends
static int countMutualFriends(Graph* graph, int user1_index, const char* user2) {
    int count = 0;
    Node* friends1 = graph->users[user1_index].friends;
    
    while (friends1 != NULL) {
        int friend_index = findUserIndex(graph, friends1->name);
        if (friend_index != -1) {
            Node* friends2 = graph->users[friend_index].friends;
            while (friends2 != NULL) {
                if (strcmp(friends2->name, user2) == 0) {
                    count++;
                    break;
                }
                friends2 = friends2->next;
            }
        }
        friends1 = friends1->next;
    }
    return count;
}

// Recommend people you may know
void recommendPeopleYouMayKnow(Graph* graph, const char* username) {
    int user_index = findUserIndex(graph, username);
    if (user_index == -1) {
        printf("User not found.\n");
        return;
    }

    printf("People You May Know for %s:\n", username);
    bool found = false;

    // Create an array to store recommendations with their mutual friend counts
    struct Recommendation {
        char name[MAX_NAME];
        int mutual_friends;
    } recommendations[MAX_USERS];
    int rec_count = 0;

    // Find potential recommendations
    for (int i = 0; i < graph->user_count; i++) {
        if (!graph->users[i].active || i == user_index) continue;

        // Check if already friends
        bool is_friend = false;
        Node* current = graph->users[user_index].friends;
        while (current != NULL) {
            if (strcmp(current->name, graph->users[i].name) == 0) {
                is_friend = true;
                break;
            }
            current = current->next;
        }

        if (!is_friend) {
            int mutual = countMutualFriends(graph, user_index, graph->users[i].name);
            if (mutual > 0) {
                strcpy(recommendations[rec_count].name, graph->users[i].name);
                recommendations[rec_count].mutual_friends = mutual;
                rec_count++;
                found = true;
            }
        }
    }

    // Sort recommendations by mutual friend count (bubble sort)
    for (int i = 0; i < rec_count - 1; i++) {
        for (int j = 0; j < rec_count - i - 1; j++) {
            if (recommendations[j].mutual_friends < recommendations[j + 1].mutual_friends) {
                struct Recommendation temp = recommendations[j];
                recommendations[j] = recommendations[j + 1];
                recommendations[j + 1] = temp;
            }
        }
    }

    // Print recommendations
    for (int i = 0; i < rec_count; i++) {
        printf("%s (%d mutual friends)\n", 
               recommendations[i].name, 
               recommendations[i].mutual_friends);
    }

    if (!found) {
        printf("No recommendations found.\n");
    }
}

// Find shortest path between two users using BFS
void shortestPathBFS(Graph* graph, const char* start, const char* end) {
    int start_index = findUserIndex(graph, start);
    int end_index = findUserIndex(graph, end);
    
    if (start_index == -1 || end_index == -1) {
        printf("One or both users not found.\n");
        return;
    }

    // Initialize BFS data structures
    bool visited[MAX_USERS] = {false};
    int parent[MAX_USERS];
    memset(parent, -1, sizeof(parent));
    
    // Queue for BFS
    int queue[MAX_USERS];
    int front = 0, rear = 0;
    
    // Start BFS
    visited[start_index] = true;
    queue[rear++] = start_index;
    bool found = false;
    
    while (front < rear) {
        int current = queue[front++];
        
        if (current == end_index) {
            found = true;
            break;
        }
        
        Node* neighbor = graph->users[current].friends;
        while (neighbor != NULL) {
            int neighbor_index = findUserIndex(graph, neighbor->name);
            if (neighbor_index != -1 && !visited[neighbor_index]) {
                visited[neighbor_index] = true;
                parent[neighbor_index] = current;
                queue[rear++] = neighbor_index;
            }
            neighbor = neighbor->next;
        }
    }
    
    if (!found) {
        printf("No connection between %s and %s\n", start, end);
        return;
    }
    
    // Reconstruct and print path
    int path[MAX_USERS];
    int path_length = 0;
    int current = end_index;
    
    while (current != -1) {
        path[path_length++] = current;
        current = parent[current];
    }
    
    printf("Shortest path: ");
    for (int i = path_length - 1; i >= 0; i--) {
        printf("%s%s", graph->users[path[i]].name, i > 0 ? " -> " : "");
    }
    printf("\n");
}

// Helper function to check if a user is in an array
static bool isInArray(int* array, int size, int value) {
    for (int i = 0; i < size; i++) {
        if (array[i] == value) return true;
    }
    return false;
}

// Find cliques in the graph
void findCliques(Graph* graph) {
    printf("Cliques (groups of 3+ mutually connected users):\n");
    bool found = false;
    
    // For each user
    for (int i = 0; i < graph->user_count; i++) {
        if (!graph->users[i].active) continue;
        
        // Get friends of first user
        Node* friend1 = graph->users[i].friends;
        while (friend1 != NULL) {
            int friend1_index = findUserIndex(graph, friend1->name);
            if (friend1_index <= i) {
                friend1 = friend1->next;
                continue;
            }
            
            // Get friends of second user
            Node* friend2 = friend1->next;
            while (friend2 != NULL) {
                int friend2_index = findUserIndex(graph, friend2->name);
                if (friend2_index <= friend1_index) {
                    friend2 = friend2->next;
                    continue;
                }
                
                // Check if friend2 is connected to friend1
                bool connected = false;
                Node* temp = graph->users[friend1_index].friends;
                while (temp != NULL) {
                    if (strcmp(temp->name, friend2->name) == 0) {
                        connected = true;
                        break;
                    }
                    temp = temp->next;
                }
                
                if (connected) {
                    printf("Clique found: %s, %s, %s\n",
                           graph->users[i].name,
                           friend1->name,
                           friend2->name);
                    found = true;
                }
                
                friend2 = friend2->next;
            }
            friend1 = friend1->next;
        }
    }
    
    if (!found) {
        printf("No cliques found.\n");
    }
}

// Friend request system implementation
bool sendFriendRequest(Graph* graph, const char* from, const char* to) {
    int fromIndex = findUserIndex(graph, from);
    int toIndex = findUserIndex(graph, to);
    
    if (fromIndex == -1 || toIndex == -1) {
        return false;
    }
    
    // Check if already friends
    Node* current = graph->users[fromIndex].friends;
    while (current != NULL) {
        if (strcmp(current->name, to) == 0) {
            printf("Already friends with %s.\n", to);
            return false;
        }
        current = current->next;
    }
    
    // Check if request already exists
    User* toUser = &graph->users[toIndex];
    for (int i = 0; i < toUser->pendingRequestCount; i++) {
        if (strcmp(toUser->pendingRequests[i].from, from) == 0) {
            printf("Friend request already sent to %s.\n", to);
            return false;
        }
    }
    
    if (toUser->pendingRequestCount >= MAX_PENDING_REQUESTS) {
        printf("%s's friend request inbox is full.\n", to);
        return false;
    }
    
    // Add new request
    FriendRequest* request = &toUser->pendingRequests[toUser->pendingRequestCount++];
    strcpy(request->from, from);
    strcpy(request->to, to);
    request->status = REQUEST_PENDING;
    request->timestamp = time(NULL);
    
    printf("Friend request sent to %s.\n", to);
    return true;
}

// Network statistics and visualization
void displayNetworkStats(Graph* graph) {
    int totalUsers = 0;
    int totalFriendships = 0;
    int maxFriends = 0;
    char mostConnectedUser[MAX_NAME] = "";
    
    for (int i = 0; i < graph->user_count; i++) {
        if (!graph->users[i].active) continue;
        totalUsers++;
        
        int friendCount = 0;
        Node* current = graph->users[i].friends;
        while (current != NULL) {
            friendCount++;
            current = current->next;
        }
        totalFriendships += friendCount;
        
        if (friendCount > maxFriends) {
            maxFriends = friendCount;
            strcpy(mostConnectedUser, graph->users[i].name);
        }
    }
    
    totalFriendships /= 2; // Each friendship is counted twice
    
    printf("\n=== Network Statistics ===\n");
    printf("Total Users: %d\n", totalUsers);
    printf("Total Friendships: %d\n", totalFriendships);
    printf("Average Friends per User: %.2f\n", totalUsers > 0 ? (float)totalFriendships / totalUsers : 0);
    printf("Most Connected User: %s (%d friends)\n", mostConnectedUser, maxFriends);
    printf("Total Groups: %d\n", graph->group_count);
}

void visualizeFriendNetwork(Graph* graph, const char* username) {
    int index = findUserIndex(graph, username);
    if (index == -1) {
        printf("User not found.\n");
        return;
    }
    
    // Get user's profile
    User* user = &graph->users[index];
    UserProfile* profile = &user->profile;
    
    // Print user header with profile
    printf("\n+================================================+\n");
    printf("| Network Visualization for: %s\n", username);
    printf("| Location: %s\n", profile->location[0] ? profile->location : "Not set");
    printf("| Age: %d\n", profile->age);
    printf("+================================================+\n");
    
    // Count total friends
    int friendCount = 0;
    Node* countNode = user->friends;
    while (countNode != NULL) {
        friendCount++;
        countNode = countNode->next;
    }
    
    printf("| Total Direct Connections: %d\n", friendCount);
    printf("+================================================+\n");
    
    // Print central user
    printf("|               .---------------.\n");
    printf("|               |    %*s    |\n", -10, username);
    printf("|               '---------------'\n");
    
    // First level friends
    Node* friend1 = user->friends;
    int count = 0;
    while (friend1 != NULL) {
        // Print connection line
        printf("|               |\n");
        if (count == friendCount - 1) {
            printf("|               `------.\n");
        } else {
            printf("|               |------.\n");
        }
        
        // Print friend box
        printf("|          .----'-------'----.\n");
        printf("|          |     %*s     |", -10, friend1->name);
        
        // Get friend's profile
        int friend1Index = findUserIndex(graph, friend1->name);
        if (friend1Index != -1) {
            UserProfile* friendProfile = &graph->users[friend1Index].profile;
            if (friendProfile->location[0]) {
                printf(" [%s]", friendProfile->location);
            }
        }
        printf("\n");
        printf("|          '----------------'\n");
        
        // Second level friends
        if (friend1Index != -1) {
            Node* friend2 = graph->users[friend1Index].friends;
            int subCount = 0;
            while (friend2 != NULL) {
                if (strcmp(friend2->name, username) != 0) {
                    if (subCount == 0) {
                        printf("|                   |\n");
                    }
                    if (friend2->next == NULL || strcmp(friend2->next->name, username) == 0) {
                        printf("|                   `---- %s\n", friend2->name);
                    } else {
                        printf("|                   |---- %s\n", friend2->name);
                    }
                    subCount++;
                }
                friend2 = friend2->next;
            }
            if (subCount > 0) {
                printf("|\n");
            }
        }
        
        friend1 = friend1->next;
        count++;
    }
    
    // Print group memberships
    printf("+================================================+\n");
    printf("| Group Memberships:\n");
    bool foundGroup = false;
    for (int i = 0; i < graph->group_count; i++) {
        if (graph->groups[i].active) {
            for (int j = 0; j < graph->groups[i].memberCount; j++) {
                if (strcmp(graph->groups[i].members[j], username) == 0) {
                    printf("| * %s%s\n", 
                           graph->groups[i].name,
                           strcmp(graph->groups[i].admin, username) == 0 ? " (Admin)" : "");
                    foundGroup = true;
                }
            }
        }
    }
    if (!foundGroup) {
        printf("| * No group memberships\n");
    }
    
    printf("+================================================+\n");
}

// Group management functions
int createGroup(Graph* graph, const char* groupName, const char* admin) {
    if (graph->group_count >= MAX_GROUPS) {
        return -1;
    }
    
    // Check if group name already exists
    for (int i = 0; i < graph->group_count; i++) {
        if (strcmp(graph->groups[i].name, groupName) == 0 && graph->groups[i].active) {
            return -1;
        }
    }
    
    Group* newGroup = &graph->groups[graph->group_count];
    strcpy(newGroup->name, groupName);
    strcpy(newGroup->admin, admin);
    strcpy(newGroup->members[0], admin);
    newGroup->memberCount = 1;
    newGroup->active = true;
    
    return graph->group_count++;
}

bool addUserToGroup(Graph* graph, const char* groupName, const char* username) {
    // Find group
    int groupIndex = -1;
    for (int i = 0; i < graph->group_count; i++) {
        if (strcmp(graph->groups[i].name, groupName) == 0 && graph->groups[i].active) {
            groupIndex = i;
            break;
        }
    }
    
    if (groupIndex == -1) return false;
    
    Group* group = &graph->groups[groupIndex];
    
    // Check if user exists
    if (findUserIndex(graph, username) == -1) return false;
    
    // Check if user is already in group
    for (int i = 0; i < group->memberCount; i++) {
        if (strcmp(group->members[i], username) == 0) {
            return false;
        }
    }
    
    // Add user to group
    if (group->memberCount >= MAX_USERS) return false;
    strcpy(group->members[group->memberCount++], username);
    return true;
}

void displayGroupMembers(Graph* graph, const char* groupName) {
    // Find group
    int groupIndex = -1;
    for (int i = 0; i < graph->group_count; i++) {
        if (strcmp(graph->groups[i].name, groupName) == 0 && graph->groups[i].active) {
            groupIndex = i;
            break;
        }
    }
    
    if (groupIndex == -1) {
        printf("Group not found.\n");
        return;
    }
    
    Group* group = &graph->groups[groupIndex];
    printf("\n=== Members of %s ===\n", groupName);
    printf("Admin: %s\n", group->admin);
    printf("Members (%d):\n", group->memberCount);
    for (int i = 0; i < group->memberCount; i++) {
        printf("%d. %s\n", i + 1, group->members[i]);
    }
}

bool respondToFriendRequest(Graph* graph, const char* from, const char* to, bool accept) {
    int toIndex = findUserIndex(graph, to);
    if (toIndex == -1) return false;
    
    User* toUser = &graph->users[toIndex];
    int requestIndex = -1;
    
    // Find the request
    for (int i = 0; i < toUser->pendingRequestCount; i++) {
        if (strcmp(toUser->pendingRequests[i].from, from) == 0) {
            requestIndex = i;
            break;
        }
    }
    
    if (requestIndex == -1) {
        printf("No pending request found from %s.\n", from);
        return false;
    }
    
    if (accept) {
        // Add friendship
        if (addFriendship(graph, from, to)) {
            printf("Friend request from %s accepted.\n", from);
        } else {
            printf("Failed to add friendship.\n");
            return false;
        }
    } else {
        printf("Friend request from %s rejected.\n", from);
    }
    
    // Remove request
    for (int i = requestIndex; i < toUser->pendingRequestCount - 1; i++) {
        toUser->pendingRequests[i] = toUser->pendingRequests[i + 1];
    }
    toUser->pendingRequestCount--;
    
    return true;
}

void displayPendingRequests(Graph* graph, const char* username) {
    int index = findUserIndex(graph, username);
    if (index == -1) {
        printf("User not found.\n");
        return;
    }
    
    User* user = &graph->users[index];
    if (user->pendingRequestCount == 0) {
        printf("No pending friend requests.\n");
        return;
    }
    
    printf("\nPending Friend Requests for %s:\n", username);
    for (int i = 0; i < user->pendingRequestCount; i++) {
        FriendRequest* request = &user->pendingRequests[i];
        char* timeStr = ctime(&request->timestamp);
        timeStr[strlen(timeStr)-1] = '\0'; // Remove newline
        printf("%d. From: %s (Sent: %s)\n", i + 1, request->from, timeStr);
    }
}

// Ensure data directory exists
bool ensureDataDirectory() {
    #ifdef _WIN32
    return system("if not exist social_network_data mkdir social_network_data") == 0;
    #else
    return system("mkdir -p social_network_data") == 0;
    #endif
}

// Save graph data to files
bool saveGraphToFiles(Graph* graph) {
    if (!ensureDataDirectory()) {
        printf("Failed to create data directory.\n");
        return false;
    }

    // Save users and their profiles
    FILE* userFile = fopen(USERS_FILE, "wb");
    FILE* profileFile = fopen(PROFILES_FILE, "wb");
    if (!userFile || !profileFile) {
        printf("Failed to open user or profile files for writing.\n");
        return false;
    }

    // Write user count
    fwrite(&graph->user_count, sizeof(int), 1, userFile);

    // Write each user and their profile
    for (int i = 0; i < graph->user_count; i++) {
        fwrite(&graph->users[i].active, sizeof(bool), 1, userFile);
        fwrite(graph->users[i].name, sizeof(char), MAX_NAME, userFile);
        if (graph->users[i].active) {
            fwrite(&graph->users[i].profile, sizeof(UserProfile), 1, profileFile);
        }
    }

    fclose(userFile);
    fclose(profileFile);

    // Save friendships
    FILE* friendFile = fopen(FRIENDSHIPS_FILE, "wb");
    if (!friendFile) {
        printf("Failed to open friendship file for writing.\n");
        return false;
    }

    // Write friendships for each user
    for (int i = 0; i < graph->user_count; i++) {
        if (!graph->users[i].active) continue;

        Node* current = graph->users[i].friends;
        int friendCount = 0;
        Node* temp = current;
        while (temp) {
            friendCount++;
            temp = temp->next;
        }

        // Write user name and friend count
        fwrite(graph->users[i].name, sizeof(char), MAX_NAME, friendFile);
        fwrite(&friendCount, sizeof(int), 1, friendFile);

        // Write each friend's name
        while (current) {
            fwrite(current->name, sizeof(char), MAX_NAME, friendFile);
            current = current->next;
        }
    }

    fclose(friendFile);

    // Save groups
    FILE* groupFile = fopen(GROUPS_FILE, "wb");
    if (!groupFile) {
        printf("Failed to open group file for writing.\n");
        return false;
    }

    fwrite(&graph->group_count, sizeof(int), 1, groupFile);
    for (int i = 0; i < graph->group_count; i++) {
        fwrite(&graph->groups[i], sizeof(Group), 1, groupFile);
    }

    fclose(groupFile);

    // Save friend requests
    FILE* requestFile = fopen(REQUESTS_FILE, "wb");
    if (!requestFile) {
        printf("Failed to open request file for writing.\n");
        return false;
    }

    for (int i = 0; i < graph->user_count; i++) {
        if (!graph->users[i].active) continue;

        fwrite(graph->users[i].name, sizeof(char), MAX_NAME, requestFile);
        fwrite(&graph->users[i].pendingRequestCount, sizeof(int), 1, requestFile);
        fwrite(graph->users[i].pendingRequests, 
               sizeof(FriendRequest), 
               graph->users[i].pendingRequestCount, 
               requestFile);
    }

    fclose(requestFile);
    return true;
}

// Load graph data from files
bool loadGraphFromFiles(Graph* graph) {
    // Initialize graph
    graph->user_count = 0;
    graph->group_count = 0;

    // Load users and their profiles
    FILE* userFile = fopen(USERS_FILE, "rb");
    FILE* profileFile = fopen(PROFILES_FILE, "rb");
    if (!userFile || !profileFile) {
        return false;  // No saved data
    }

    // Read user count
    fread(&graph->user_count, sizeof(int), 1, userFile);

    // Read each user and their profile
    for (int i = 0; i < graph->user_count; i++) {
        fread(&graph->users[i].active, sizeof(bool), 1, userFile);
        fread(graph->users[i].name, sizeof(char), MAX_NAME, userFile);
        graph->users[i].friends = NULL;
        if (graph->users[i].active) {
            fread(&graph->users[i].profile, sizeof(UserProfile), 1, profileFile);
        }
    }

    fclose(userFile);
    fclose(profileFile);

    // Load friendships
    FILE* friendFile = fopen(FRIENDSHIPS_FILE, "rb");
    if (friendFile) {
        while (!feof(friendFile)) {
            char userName[MAX_NAME];
            int friendCount;

            if (fread(userName, sizeof(char), MAX_NAME, friendFile) != MAX_NAME) break;
            if (fread(&friendCount, sizeof(int), 1, friendFile) != 1) break;

            for (int i = 0; i < friendCount; i++) {
                char friendName[MAX_NAME];
                if (fread(friendName, sizeof(char), MAX_NAME, friendFile) != MAX_NAME) break;

                // Recreate friendship node
                int userIndex = findUserIndex(graph, userName);
                if (userIndex != -1) {
                    Node* newNode = (Node*)malloc(sizeof(Node));
                    strcpy(newNode->name, friendName);
                    newNode->next = graph->users[userIndex].friends;
                    graph->users[userIndex].friends = newNode;
                }
            }
        }
        fclose(friendFile);
    }

    // Load groups
    FILE* groupFile = fopen(GROUPS_FILE, "rb");
    if (groupFile) {
        fread(&graph->group_count, sizeof(int), 1, groupFile);
        fread(graph->groups, sizeof(Group), graph->group_count, groupFile);
        fclose(groupFile);
    }

    // Load friend requests
    FILE* requestFile = fopen(REQUESTS_FILE, "rb");
    if (requestFile) {
        while (!feof(requestFile)) {
            char userName[MAX_NAME];
            int requestCount;

            if (fread(userName, sizeof(char), MAX_NAME, requestFile) != MAX_NAME) break;
            if (fread(&requestCount, sizeof(int), 1, requestFile) != 1) break;

            int userIndex = findUserIndex(graph, userName);
            if (userIndex != -1) {
                graph->users[userIndex].pendingRequestCount = requestCount;
                fread(graph->users[userIndex].pendingRequests,
                      sizeof(FriendRequest),
                      requestCount,
                      requestFile);
            }
        }
        fclose(requestFile);
    }

    return true;
}

// Clean up the graph
bool clearAllData() {
    bool success = true;
    
    // Try to remove each data file
    if (remove(USERS_FILE) != 0 && errno != ENOENT) success = false;
    if (remove(FRIENDSHIPS_FILE) != 0 && errno != ENOENT) success = false;
    if (remove(PROFILES_FILE) != 0 && errno != ENOENT) success = false;
    if (remove(GROUPS_FILE) != 0 && errno != ENOENT) success = false;
    if (remove(REQUESTS_FILE) != 0 && errno != ENOENT) success = false;

    // Try to remove the data directory
    #ifdef _WIN32
    if (rmdir(DATA_DIR) != 0 && errno != ENOENT) success = false;
    #else
    if (rmdir(DATA_DIR) != 0 && errno != ENOENT) success = false;
    #endif

    return success;
}

void destroyGraph(Graph* graph) {
    if (graph == NULL) return;
    
    // Save data before cleanup
    saveGraphToFiles(graph);
    
    for (int i = 0; i < graph->user_count; i++) {
        Node* current = graph->users[i].friends;
        while (current != NULL) {
            Node* temp = current;
            current = current->next;
            free(temp);
        }
    }
    
    free(graph);
}
