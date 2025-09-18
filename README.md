# Social Network System

A command-line based social networking system implemented in C that demonstrates graph theory concepts and social network analysis.

## Features

### 1. User Management
- Create and manage user profiles
- Store user information (name, age, location, bio)
- Remove users from the network
- Persistent data storage across sessions

### 2. Friendship Management
- Add/remove friendships (bidirectional connections)
- Send and receive friend requests
- Accept or reject pending friend requests
- View friendship status and connections

### 3. Group Management
- Create social groups with admins
- Add/remove members from groups
- View group memberships and details
- Support for multiple group memberships per user

### 4. Network Analysis
- Find mutual friends between users
- Get personalized friend recommendations
- Calculate shortest path between users (degrees of separation)
- Identify social circles (cliques)
- Generate network statistics

### 5. Visualization
- ASCII-art visualization of friend networks
- Hierarchical display of connections
- Show direct and indirect relationships
- Visual representation of group memberships

## Technical Implementation

### Data Structures
- Graph implementation using adjacency lists
- User profiles using structs
- Friend requests queue
- Group membership tracking

### Algorithms
- Breadth-First Search (BFS) for shortest paths
- Clique detection algorithm
- Friend recommendation system based on mutual connections
- Efficient graph traversal methods

## How to Use

### Compilation
```bash
gcc -o social_network main.c social_graph.c
```

### Running the Program
```bash
./social_network
```

### Available Commands

#### User Management
- `add_user <name>` - Add a new user
- `remove_user <name>` - Remove a user
- `set_profile <name> <age> <location>,<bio>` - Update user profile
- `
 - Display user profile

#### Friendship Management
- `add_friendship <user1> <user2>` - Add friendship between users
- `remove_friendship <user1> <user2>` - Remove friendship
- `send_request <from> <to>` - Send a friend request
- `accept_request <from>` - Accept a friend request
- `reject_request <from>` - Reject a friend request
- `show_requests` - Display pending friend requests

#### Group Management
- `create_group <name> <admin>` - Create a new group
- `add_to_group <group> <user>` - Add user to group
- `show_group <name>` - Display group members

#### Network Analysis
- `mutual_friends <user1> <user2>` - Find mutual friends
- `recommend <name>` - Get friend recommendations
- `shortest_path <user1> <user2>` - Find shortest connection path
- `find_cliques` - Find social circles
- `visualize <name>` - Show network visualization
- `stats` - Display network statistics

### Example Usage

1. Create users and profiles:
```
add_user John
set_profile John 25 "New York,Software Engineer"
add_user Emma
set_profile Emma 28 "San Francisco,UX Designer"
```

2. Manage friendships:
```
add_friendship John Emma
send_request John Charlie
accept_request John
```

3. Create and manage groups:
```
create_group TechTeam John
add_to_group TechTeam Emma
show_group TechTeam
```

4. Analyze network:
```
visualize John
mutual_friends John Emma
recommend John
shortest_path John Charlie
```

## Data Persistence

The system maintains persistence across sessions by saving data to files:
- User accounts and profiles
- Friendship connections
- Group information
- Pending friend requests

Data is automatically loaded when starting the program and saved when exiting.

## Sample Data

Two test scripts are provided to demonstrate the system's capabilities:
1. `test_script1.txt` - Basic network setup with core features
2. `test_script2.txt` - Complex network with multiple interconnections

## Technical Requirements

- C compiler (GCC recommended)
- Standard C libraries
- Terminal with ASCII support
- Minimum terminal width: 80 characters

## Implementation Details

### Memory Management
- Dynamic allocation for adjacency lists
- Proper cleanup of allocated memory
- Efficient resource management

### Error Handling
- Input validation
- Memory allocation checks
- File I/O error handling
- Invalid command handling

### Limitations
- Maximum users: 100
- Maximum name length: 50 characters
- Maximum groups: 20
- Maximum pending requests: 50 per user

## Contributing

To contribute to this project:
1. Fork the repository
2. Create a feature branch
3. Commit your changes
4. Create a pull request

## Future Enhancements

Planned features for future versions:
- GUI interface
- Network export/import
- Advanced graph algorithms
- Real-time notifications
- Profile pictures support
- Message system
- Activity feed
- Privacy settings
- Network metrics and analytics

## License

This project is open source and available under the MIT License.
