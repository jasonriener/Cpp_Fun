# Mad Libs

A console Mad Libs game in C++. Prompts for 9 words (name, place, nouns, adjectives, verbs, an adverb), validates each input (re-prompts on empty/whitespace-only entries, trims and capitalizes where appropriate), then lets the player pick a story genre from a menu (Horror, Sci-Fi, or Western). Each story branches on a couple of the player's own word choices before assembling the final result.

Single-file build:

```
g++ Main.cpp -o Main
```
