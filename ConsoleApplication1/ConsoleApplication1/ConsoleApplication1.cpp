#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
using namespace std;
using namespace std::chrono_literals;

// Helper function to introduce a small, fixed delay for better readability/pacing
void pause() { this_thread::sleep_for(1s); }

// ---------------------------
// Node structure for story tree
// Represents a single point in the story (a scene or an ending)
// ---------------------------
struct StoryNode {
    string text;                     // Story description displayed to the player
    vector<string> choices;          // Player options presented as numbered choices
    vector<StoryNode*> next;         // Pointers to the subsequent StoryNodes (child branches)
    bool isEnding = false;           // Flag to indicate if this node terminates the game branch
    string endingTitle;              // Optional title displayed upon reaching an ending
};

// Display the current node's text and options
void showNode(StoryNode* node) {
    cout << "\n-------------------------------------------------\n";
    cout << node->text << "\n";

    // Special display logic for an ending node
    if (node->isEnding) {
        pause();
        // Display the ending title
        cout << "\n*** " << node->endingTitle << " ***\n";
        // Prompt for replay (options are hardcoded in playStory logic)
        cout << "\nWould you like to play again?\n1: Yes\n2: No\nYou: ";
        return;
    }

    // Display numbered choices for non-ending nodes
    for (size_t i = 0; i < node->choices.size(); ++i) {
        cout << i + 1 << ": " << node->choices[i] << "\n";
    }
    cout << "You: ";
}

// Recursive function to traverse and play the story
// 'node' is the current position, 'start' is the root node (needed for replay)
void playStory(StoryNode* node, StoryNode* start) {
    if (!node) return; // Base case: safety check

    showNode(node);
    int choice;
    // Get player input
    cin >> choice;

    // Logic specifically for an ending node
    if (node->isEnding) {
        if (choice == 1) {
            // Replay: start the story again from the beginning (using the 'start' pointer)
            playStory(start, start);
            return;
        }
        else {
            // Quit: print final message and exit the recursion
            cout << "\nAshfall Island sinks beneath the waves...\n";
            pause();
            cout << "But the echoes remain.\n";
            pause();
            cout << "\n--- THE END ---\n";
            return;
        }
    }

    // Logic for non-ending nodes (story branches)
    // Check if the input choice is valid (1 to number of options)
    if (choice >= 1 && choice <= (int)node->next.size()) {
        pause();
        // Recurse to the next node corresponding to the choice
        // choice - 1 is used because player choices are 1-indexed, vector is 0-indexed
        playStory(node->next[choice - 1], start);
    }
    else {
        // Handle invalid input
        cout << "Invalid choice. Try again.\n";
        // Re-call playStory on the *current* node to prompt the user again
        playStory(node, start);
    }
}

int main() {
    // ---------------------------
    // Create endings (leaf nodes of the story tree)
    // All endings have the same fixed 'Play again/Quit' choices
    // ---------------------------
    StoryNode endingA{ "You touch the black stone. Visions consume you as your body dissolves into light and shadow.",
                      {"Play again", "Quit"}, {}, true, "Ending A: The Vessel" };
    StoryNode endingB{ "You flee to the beach, firing your flare gun. A distant ship responds through the fog.",
                      {"Play again", "Quit"}, {}, true, "Ending B: The Survivor" };
    StoryNode endingC{ "You press your hand on the console, sacrificing yourself to reseal the Entity forever.",
                      {"Play again", "Quit"}, {}, true, "Ending C: The Guardian" };
    StoryNode endingD{ "You override the system and flee as the island implodes behind you, carrying forbidden knowledge.",
                      {"Play again", "Quit"}, {}, true, "Ending D: The Escapee" };
    StoryNode endingE{ "The lights die. Footsteps echo. Something cold grips your shoulder. You vanish into the dark.",
                      {"Play again", "Quit"}, {}, true, "Ending E: The Taken" };

    // ---------------------------
    // Create mid-level branches (connecting to endings)
    // ---------------------------

    // Fissure path: leads to C or D
    StoryNode fissure{
        "You descend into a glowing fissure beneath the island. Machinery hums around a black, pulsing heart.",
        {"Sacrifice yourself to seal the Entity", "Override the system and escape"},
        {&endingC, &endingD}
    };

    // Outpost upstairs branch: leads to B or Fissure
    StoryNode outpostUpstairs{
        "You climb the stairs. A terrified scientist gives you a keycard. The floor cracks open, revealing a glowing fissure below.",
        {"Escape through the window", "Descend into the fissure"},
        {&endingB, &fissure}
    };

    // Outpost barricade branch: leads to E (both options lead to the same ending)
    StoryNode outpostBarricade{
        "You barricade the door and search the lab. The lights flicker... and you hear breathing behind you.",
        {"Hide quietly", "Call out for help"},
        {&endingE, &endingE}
    };

    // Outpost main node: leads to OutpostUpstairs or OutpostBarricade
    StoryNode outpost{
        "You enter the outpost. Monitors flash warnings: 'CONTAINMENT BREACHED. DO NOT ENGAGE.' Footsteps echo upstairs.",
        {"Investigate the upper floor", "Barricade the door and search the lab"},
        {&outpostUpstairs, &outpostBarricade}
    };

    // Jungle path: leads to A or B
    StoryNode jungle{
        "You follow the footprints into the jungle. In a clearing, a black stone pulses within a ritual pit.",
        {"Touch the stone", "Flee back to the beach"},
        {&endingA, &endingB}
    };

    // Wreck path: both choices lead to the Outpost
    StoryNode wreck{
        "You search the wrecked ship. Among twisted metal, you find a flare gun and a journal soaked in seawater.",
        {"Read the journal and head to the outpost", "Search deeper in the wreck"},
        {&outpost, &outpost}
    };

    // ---------------------------
    // Create root (start) node
    // This is the beginning of the story and is passed as 'start' in the playStory function.
    // ---------------------------
    StoryNode start{
        "You awaken on the black shore of Ashfall Island. The sea roars behind you. Ahead lie a wrecked ship, a distant outpost, and footprints leading into the jungle.",
        {"Search the wreck", "Head to the outpost", "Follow the footprints"},
        {&wreck, &outpost, &jungle}
    };

    // ---------------------------
    // Start the game
    // ---------------------------
    cout << "=== Echoes of Ashfall Island ===\n";
    pause();
    // Start the recursive story traversal. Both arguments are the 'start' node.
    playStory(&start, &start);
    return 0;
}