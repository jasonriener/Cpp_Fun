// Jason Riener
// CS211 C++
// Mad Libs

#include <iostream>
#include <string>
#include <cctype>
using namespace std;

//Trimming Whitespace
string trim(const string &str) {
  int start = -1;
  int end = -1;
         // find first non-whitespace char
    for (int i = 0; i < (int)str.size(); i++) {
      if (!isspace(static_cast<unsigned char>(str[i]))) {
        start = i;
        break;
      }
    }
        // find last non-whitespace char
  for (int i = (int)str.size() - 1; i >= 0; i--) {
    if (!isspace(static_cast<unsigned char>(str[i]))) {
      end = i;  
      break;
    }
  }
        // if all whitespace, return empty string
  if (start == -1 || end == -1){
    return "";
  }
  
  return str.substr(start, end - start + 1);
}


// Capitalize first letter of string
string capitalizeFirst(const string &str) {
  if (str.empty()) return str;
  string result = str;
  result[0] = toupper(static_cast<unsigned char>(result[0]));
  return result;
}
// get validated input
string getValidatedInput(const string &prompt, bool capitalize = false) {
  string input;
  while(true) {
    cout << prompt;
    getline(cin, input);

    input = trim(input);

    if (input.empty()) {
      cout << " Think harder! You must fill all the blanks! " << endl;
      continue;
    }
    if (capitalize) {
      input = capitalizeFirst(input);
    }
    return input;
  }
}


int main() {
// inputs
  string name = getValidatedInput("Enter a name: ", true);
  string place = getValidatedInput("Enter a place: ", true);
  string noun1 = getValidatedInput("Enter a noun: ");
  string noun2 = getValidatedInput("Enter another noun: ");
  string adj1 = getValidatedInput("Enter an adjective: ");
  string adj2 = getValidatedInput("Enter another adjective: ");
  string verbPresent = getValidatedInput("Enter a present tense verb: ");
  string verbPast = getValidatedInput("Enter a past tense verb: ");
  string adverb = getValidatedInput("Enter an adverb: ");

// selecting a story type
  cout << endl << " Select your adventure! " << endl;
  cout << "     1. Horror " << endl;
  cout << "     2. Sci-fi " << endl;
  cout << "     3. Western " << endl;
  int choice = 0;
  string flush;
  
  while (true) {  //validates integar input of 1, 2, or 3
      cout << endl << " Enter a 1, 2, or 3: ";
      
      if (!(cin >> choice) || (choice < 1 || choice > 3)) {
          cin.clear();
          getline(cin, flush);
          cout << endl;
          cout << endl << " Invalid choice. Your adventure will go nowhwere if you keep this up!" << endl;
          cout << endl;        
          cout << endl << " Select your adventure!" << endl;
          cout << "      1. Horror " << endl;
          cout << "      2. Sci-fi " << endl;
          cout << "      3. Western " << endl;
          continue;
      }
    break;
    cin.ignore(); //clears newline
  }
  switch (choice) {
  case 1:{ //Horror
    cout << " " << name << " stepped lightly into the abandoned " << place
         << ", clutching onto a " << noun1 <<  "." << endl;

    if (adj2 == "bloody" || adj2 == "dark"){
      cout << " The walls were smeared with something " << adj2 
           << ", and the air smelled of regret and despair." << endl;
    }
      else {
        cout << " The atmosphere was oddly " << adj2 
             << ", like the calm before a reckoning." << endl;
      }
    cout << " Suddenly, a " << noun2 << " appeared and " << verbPast
         << " across the hallway!" << endl;
    
    cout << " " << name << " tried to " << verbPresent << " " << adverb
         << ", but the door slammed shut." << endl;

    cout << " The whispers grew louder and louder. Something was watching....." 
         << endl;

    break;
  }


  case 2: { //Sci-Fi
    cout << " Commander " << name << " landed with his troops on the surface of " 
         << place << " in the ship \"" << noun1 << "\".\n";

    if (noun2 == "robot" || noun2 == "alien"){
      cout << " A " << adj1 << " " << noun2
           << " greeted them with a strange gesture." << endl;
    }
      else {
        cout << " The scanners detected a " << adj1 << " anomaly near the " <<
             noun2 << "." << endl;
      }
    cout << " The terrain was " << adj2 << ", and visibility was low, when " << endl;
    cout << " suddenly, the ground " << verbPast << " beneath their feet." << endl;
    cout << " " << name << " shouted \"" << verbPresent << "!\" and ran " << adverb
         << " toward the escape pod." << endl;
    cout << " Misson log: survival uncertain." << endl;
    break;
  }

  case 3: { //Western
    cout << " " << name << " rode into " << place << " on a " << adj1 << " horse named \"" 
         << noun1 << "\"." << endl;

    if (verbPast == "shot" || verbPast == "robbed") {
      cout << " Rumors spread that someone had " << verbPast << " the horse named \"" 
           << noun1 << "\".\n";
    }
      else {
        cout << " The sheriff claimed someone had " << verbPast
                     << " the saloon last night." << endl;
      }

      cout << " The dusty streets were lined with " << adj2 << " buildings." << endl;
      cout << " A tumbleweed rolled past a " << noun2 << " as " << name 
           << " prepared to " << verbPresent << " " << adverb << "." << endl;
      cout << " The showdown was about to begin....." << endl;
      break;
    }
    default:
      cout << "Invalid choice. Your adventure is going nowhwere if you keep this up." << endl;
    break;
    }

  cout<< " --- The End --- " << endl;
  return 0;
}