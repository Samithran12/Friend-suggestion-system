#include "social_graph.h"

#define MAX_COMMAND_LENGTH 100

void printHelp() {
    printf("\nAvailable commands:\n");
    printf("=== User Management ===\n");
    printf("add_user <name> - Add a new user\n");
    printf("remove_user <name> - Remove a user\n");
    printf("set_profile <name> <age> <location> <bio> - Update user profile\n");
    printf("show_profile <name> - Display user profile\n");
    
    printf("\n=== Friendship Management ===\n");
    printf("send_request <from> <to> - Send a friend request\n");
    printf("accept_request <from> - Accept a friend request\n");
    printf("reject_request <from> - Reject a friend request\n");
    printf("show_requests - Display pending friend requests\n");
    printf("add_friendship <user1> <user2> - Add friendship between two users\n");
    printf("remove_friendship <user1> <user2> - Remove friendship between two users\n");
    
    printf("\n=== Friend Analysis ===\n");
    printf("mutual_friends <user1> <user2> - Find mutual friends between two users\n");
    printf("recommend <name> - Get friend recommendations for a user\n");
    printf("shortest_path <user1> <user2> - Find shortest path between two users\n");
    printf("find_cliques - Find all cliques in the network\n");
    printf("visualize <name> - Visualize friend network for a user\n");
    
    printf("\n=== Group Management ===\n");
    printf("create_group <name> <admin> - Create a new group\n");
    printf("add_to_group <group> <user> - Add user to a group\n");
    printf("show_group <name> - Display group members\n");
    
    printf("\n=== Network Information ===\n");
    printf("stats - Display network statistics\n");
    printf("clear_data - Delete all existing user data\n");
    printf("help - Show this help message\n");
    printf("exit - Exit the program\n\n");
}

void processCommand(Graph* graph, char* command) {
    char cmd[MAX_COMMAND_LENGTH];
    char arg1[MAX_NAME];
    char arg2[MAX_NAME];
    char arg3[MAX_BIO];
    char arg4[MAX_BIO];
    
    // Parse command and arguments
    arg1[0] = arg2[0] = arg3[0] = arg4[0] = '\0';
    sscanf(command, "%s %s %s %[^\n]", cmd, arg1, arg2, arg3);
    
    if (strcmp(cmd, "add_user") == 0) {
        if (arg1[0] == '\0') {
            printf("Usage: add_user <name>\n");
            return;
        }
        if (addUser(graph, arg1) != -1) {
            printf("User '%s' added successfully.\n", arg1);
        } else {
            printf("Failed to add user. User might already exist or maximum users reached.\n");
        }
    }
    else if (strcmp(cmd, "remove_user") == 0) {
        if (arg1[0] == '\0') {
            printf("Usage: remove_user <name>\n");
            return;
        }
        if (removeUser(graph, arg1)) {
            printf("User '%s' removed successfully.\n", arg1);
        } else {
            printf("Failed to remove user. User might not exist.\n");
        }
    }
    else if (strcmp(cmd, "add_friendship") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: add_friendship <user1> <user2>\n");
            return;
        }
        if (addFriendship(graph, arg1, arg2)) {
            printf("Friendship between '%s' and '%s' added successfully.\n", arg1, arg2);
        } else {
            printf("Failed to add friendship. Users might not exist or already friends.\n");
        }
    }
    else if (strcmp(cmd, "remove_friendship") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: remove_friendship <user1> <user2>\n");
            return;
        }
        if (removeFriendship(graph, arg1, arg2)) {
            printf("Friendship between '%s' and '%s' removed successfully.\n", arg1, arg2);
        } else {
            printf("Failed to remove friendship. Users might not exist or not friends.\n");
        }
    }
    else if (strcmp(cmd, "mutual_friends") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: mutual_friends <user1> <user2>\n");
            return;
        }
        findMutualFriends(graph, arg1, arg2);
    }
    else if (strcmp(cmd, "recommend") == 0) {
        if (arg1[0] == '\0') {
            printf("Usage: recommend <name>\n");
            return;
        }
        recommendPeopleYouMayKnow(graph, arg1);
    }
    else if (strcmp(cmd, "shortest_path") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: shortest_path <user1> <user2>\n");
            return;
        }
        shortestPathBFS(graph, arg1, arg2);
    }
    else if (strcmp(cmd, "find_cliques") == 0) {
        findCliques(graph);
    }
    else if (strcmp(cmd, "set_profile") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: set_profile <name> <age> <location> <bio>\n");
            return;
        }
        UserProfile newProfile;
        char location[MAX_LOCATION];
        char bio[MAX_BIO];
        
        // Parse the remaining arguments
        if (sscanf(arg3, "%[^,],%[^\n]", location, bio) != 2) {
            printf("Usage: set_profile <name> <age> <location>,<bio>\n");
            return;
        }
        
        newProfile.age = atoi(arg2);
        strcpy(newProfile.location, location);
        strcpy(newProfile.bio, bio);
        newProfile.joinDate = time(NULL);
        
        if (updateUserProfile(graph, arg1, &newProfile)) {
            printf("Profile updated successfully for %s.\n", arg1);
        } else {
            printf("Failed to update profile.\n");
        }
    }
    else if (strcmp(cmd, "show_profile") == 0) {
        if (arg1[0] == '\0') {
            printf("Usage: show_profile <name>\n");
            return;
        }
        displayUserProfile(graph, arg1);
    }
    else if (strcmp(cmd, "send_request") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: send_request <from> <to>\n");
            return;
        }
        sendFriendRequest(graph, arg1, arg2);
    }
    else if (strcmp(cmd, "accept_request") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: accept_request <from> <to>\n");
            return;
        }
        respondToFriendRequest(graph, arg1, arg2, true);
    }
    else if (strcmp(cmd, "reject_request") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: reject_request <from> <to>\n");
            return;
        }
        respondToFriendRequest(graph, arg1, arg2, false);
    }
    else if (strcmp(cmd, "show_requests") == 0) {
        if (arg1[0] == '\0') {
            printf("Usage: show_requests <name>\n");
            return;
        }
        displayPendingRequests(graph, arg1);
    }
    else if (strcmp(cmd, "create_group") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: create_group <name> <admin>\n");
            return;
        }
        if (createGroup(graph, arg1, arg2) != -1) {
            printf("Group '%s' created successfully with admin '%s'.\n", arg1, arg2);
        } else {
            printf("Failed to create group.\n");
        }
    }
    else if (strcmp(cmd, "add_to_group") == 0) {
        if (arg1[0] == '\0' || arg2[0] == '\0') {
            printf("Usage: add_to_group <group> <user>\n");
            return;
        }
        if (addUserToGroup(graph, arg1, arg2)) {
            printf("User '%s' added to group '%s'.\n", arg2, arg1);
        } else {
            printf("Failed to add user to group.\n");
        }
    }
    else if (strcmp(cmd, "show_group") == 0) {
        if (arg1[0] == '\0') {
            printf("Usage: show_group <name>\n");
            return;
        }
        displayGroupMembers(graph, arg1);
    }
    else if (strcmp(cmd, "stats") == 0) {
        displayNetworkStats(graph);
    }
    else if (strcmp(cmd, "visualize") == 0) {
        if (arg1[0] == '\0') {
            printf("Usage: visualize <name>\n");
            return;
        }
        visualizeFriendNetwork(graph, arg1);
    }
    else if (strcmp(cmd, "help") == 0) {
        printHelp();
    }
    else if (strcmp(cmd, "clear_data") == 0) {
        char confirm;
        printf("WARNING: This will permanently delete all user data. Are you sure? (y/n): ");
        scanf(" %c", &confirm);
        getchar(); // Clear newline from input buffer
        
        if (confirm == 'y' || confirm == 'Y') {
            if (clearAllData()) {
                printf("All user data has been deleted successfully.\n");
                // Reset the graph to initial state
                graph->user_count = 0;
                graph->group_count = 0;
                memset(graph->users, 0, sizeof(User) * MAX_USERS);
                memset(graph->groups, 0, sizeof(Group) * MAX_GROUPS);
            } else {
                printf("Failed to delete user data.\n");
            }
        } else {
            printf("Operation cancelled.\n");
        }
    }
    else if (strcmp(cmd, "exit") != 0) {
        printf("Unknown command. Type 'help' for available commands.\n");
    }
}

int main() {
    Graph* graph = createGraph();
    if (graph == NULL) {
        printf("Failed to initialize the social network.\n");
        return 1;
    }

    // Try to load existing data
    if (loadGraphFromFiles(graph)) {
        printf("Loaded existing social network data.\n");
    } else {
        printf("Starting with a new social network.\n");
    }

    char command[MAX_COMMAND_LENGTH];
    printf("Welcome to the Social Network System!\n");
    printHelp();

    while (1) {
        printf("> ");
        if (fgets(command, MAX_COMMAND_LENGTH, stdin) == NULL) {
            break;
        }

        // Remove trailing newline
        command[strcspn(command, "\n")] = 0;

        if (strcmp(command, "exit") == 0) {
            break;
        }

        processCommand(graph, command);
    }

    destroyGraph(graph);
    printf("Goodbye!\n");
    return 0;
}
