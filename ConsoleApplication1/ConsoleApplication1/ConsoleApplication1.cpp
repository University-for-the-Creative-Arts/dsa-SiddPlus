#include <iostream>
#include <string>
#include <vector>
#include <thread>
#include <chrono>
using namespace std;
using namespace std::chrono_literals;

// Small delay for readability
void pause() { this_thread::sleep_for(1s); }

// ---------------------------
// Node structure for story tree
// ---------------------------
struct StoryNode {
    string text;                      // Story description
    vector<string> choices;           // Player options
    vector<StoryNode*> next;          // Child branches
    bool isEnding = false;            // Is this node an ending?
    string endingTitle;               // Optional title for ending
};

// Display node and options
void showNode(StoryNode* node) {
    cout << "\n-------------------------------------------------\n";
    cout << node->text << "\n";

    if (node->isEnding) {
        pause();
        cout << "\n*** " << node->endingTitle << " ***\n";
        cout << "\nWould you like to play again?\n1: Yes\n2: No\nYou: ";
        return;
    }

    for (size_t i = 0; i < node->choices.size(); ++i) {
        cout << i + 1 << ": " << node->choices[i] << "\n";
    }
    cout << "You: ";
}

// Recursive story traversal
void playStory(StoryNode* node, StoryNode* start) {
   if (!node) return;

    showNode(node);
    int choice;
    cin >> choice;

    // Ending replay logic
    if (node->isEnding) {
        if (choice == 1) {
            playStory(start, start);
            return;
        }
        else {
            cout << "\nAshfall Island sinks beneath the waves...\n";
            pause();
            cout << "But the echoes remain.\n";
            pause();
            cout << "\n--- THE END ---\n";
            return;
        }
    }

    // Traverse to next node
    if (choice >= 1 && choice <= (int)node->next.size()) {
        pause();
        playStory(node->next[choice - 1], start);
    }
    else {
        cout << "Invalid choice. Try again.\n";
        playStory(node, start);
    }
}

int main() {
    // ---------------------------
    // Create endings (leaf nodes)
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
    // Create mid-level branches
    // ---------------------------

    // Fissure path
    StoryNode fissure{
        "You descend into a glowing fissure beneath the island. Machinery hums around a black, pulsing heart.",
        {"Sacrifice yourself to seal the Entity", "Override the system and escape"},
        {&endingC, &endingD}
    };

    // Outpost upstairs branch
    StoryNode outpostUpstairs{
        "You climb the stairs. A terrified scientist gives you a keycard. The floor cracks open, revealing a glowing fissure below.",
        {"Escape through the window", "Descend into the fissure"},
        {&endingB, &fissure}
    };

    // Outpost barricade branch
    StoryNode outpostBarricade{
        "You barricade the door and search the lab. The lights flicker... and you hear breathing behind you.",
        {"Hide quietly", "Call out for help"},
        {&endingE, &endingE}
    };

    // Outpost main node
    StoryNode outpost{
        "You enter the outpost. Monitors flash warnings: 'CONTAINMENT BREACHED. DO NOT ENGAGE.' Footsteps echo upstairs.",
        {"Investigate the upper floor", "Barricade the door and search the lab"},
        {&outpostUpstairs, &outpostBarricade}
    };

    // Jungle path
    StoryNode jungle{
        "You follow the footprints into the jungle. In a clearing, a black stone pulses within a ritual pit.",
        {"Touch the stone", "Flee back to the beach"},
        {&endingA, &endingB}
    };

    // Wreck path
    StoryNode wreck{
        "You search the wrecked ship. Among twisted metal, you find a flare gun and a journal soaked in seawater.",
        {"Read the journal and head to the outpost", "Search deeper in the wreck"},
        {&outpost, &outpost}
    };

    // ---------------------------
    // Create root (start) node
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
    playStory(&start, &start);
    return 0;
}
