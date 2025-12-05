The "Echoes of Ashfall Island" game utilizes a Tree Data Structure to represent its narrative. This structure was chosen because it inherently mirrors the branching, non-linear nature of a choose-your-own-adventure story, where a single starting point leads to multiple possible outcomes.

## Data Structure and Rationale

The core component of this structure is the StoryNode struct. Each StoryNode serves as a vertex in the story tree, containing the text of the scene and the logic for branching.

Key elements of the StoryNode:

string text: The content displayed to the user.

vector<string> choices: An array of human-readable options (e.g., "Search the wreck").

vector<StoryNode*> next: An array of pointers to other StoryNode objects. This is the crucial element for navigation. Since the story is a directed graph where branches do not typically circle back (except for the replay logic), a simple array of pointers is sufficient to define the next possible states.

By using pointers in the next vector, we establish explicit relationships between the nodes, directly mapping the player's choice to the subsequent scene. This design is highly intuitive for building a finite story with distinct beginnings and endings.

## Choice Storage and Navigation

Player choices are handled by an implicit mapping based on index:

Storage: The options presented to the user are stored in the choices vector.

Indexing: The game displays the options as 1, 2, 3, etc., corresponding to the 0, 1, 2 indices of the choices vector.

Navigation: The playStory function reads the player's 1-indexed choice and uses node->next[choice - 1] to retrieve the pointer to the next node. This pointer then becomes the argument for the next recursive call to playStory, effectively traversing the tree one layer deeper.

## Implementation Challenges

The primary challenge in implementing the narrative logic centered on managing the game state (the current node) and the termination conditions:

Replay Logic: The introduction of the "Play again" option required passing a reference to the root node (start) down through every recursive call of playStory. This ensures that, regardless of how deep the player is in the tree, a choice to replay can immediately jump back to the game's original starting point without having to manually rewind the call stack or rebuild the graph.

Handling Endings (isEnding): I had to implement distinct logic in showNode and playStory specifically for leaf nodes. This separation was necessary because ending nodes do not present story choices (next is empty); instead, they present the fixed "Play again/Quit" prompt, triggering the specific replay or exit behavior mentioned above. This required careful branching (if (node->isEnding)) to avoid treating an ending screen like a normal story junction.

Input Robustness: As this is a basic console application, ensuring the user enters a valid integer input (a number between 1 and the number of available options) was crucial. The current implementation includes a basic check for validity and re-prompts the user if the input is outside the expected range, preventing array index out-of-bounds errors when accessing node->next.

## Game

![DSA GIF](DSA.gif)