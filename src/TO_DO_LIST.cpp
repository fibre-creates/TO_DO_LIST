// TO_DO_LIST.cpp : This file contains the 'main' function. Program execution begins and ends there.
//

#include <iostream>
#include <string>
#include <list>
#include <ctime>
#include <fstream>
#include <stdexcept>

using namespace std;
class TODO {
    int id;  
    string discription;
    bool completed;
public:
    TODO(){
        id = 0;  
        discription ="";
        completed = false;
    }
    ~TODO() = default;

    bool create(string disc,int new_id) { // it will take a new entry;
        id = new_id; 
        discription = disc;
        return true;
    }

    int getID() const { return id; }
    string getDiscription() const { return discription; }
    bool isCompleted() const { return completed; }
    
    void setCompleted(bool val) {
        completed = val;
    }


};

void savetasks(list<TODO>& todo) {    // makes a file and  saves the tasks
    ofstream file("task.txt");
    if (!file.is_open()) {
        cout << "error opening file!";
        return;
    }
    for (auto it = todo.begin();it != todo.end();it++) {
        file << it->getID() << "," << it->getDiscription() << "," << it->isCompleted() << endl;
    }
    file.close();
}

void loadtasks(list<TODO>& todo) {      // load the tasks from last time
    ifstream file("task.txt");
    if (!file.is_open()) {
        cout << "file doesnt exist";
        return;
    }
    string line;
    while (getline(file, line)) {
        int id;
        string disc;
        bool comp;

        size_t first = line.find(',');       // size.t stores size
        size_t second = line.rfind(',');     // rfind = reverse find

        if (first == string::npos || second == first) {      // string::npos == position not found
            continue;  
        }
        id = stoi(line.substr(0, first));              // extracts / subtracts first - 0 and extracts it
        disc = line.substr(first + 1, second - first - 1);
        comp = (line.substr(second + 1) == "1");        // inner bracket extracts and outer checks if == 1 true else false 

        TODO new_item;                // push to class methods
        new_item.create(disc, id);
        new_item.setCompleted(comp);
        todo.push_back(new_item);
    }
    file.close();
}
int main()
{
    try { 
        char input_option;
        int input_id;
        string input_disc;

        string version = "v0.0.2";
        list<TODO> todo;
        list<TODO>::iterator it; //iterator in todolist

        loadtasks(todo);

        srand(time(NULL)); // brand new seed for random number generator

        while (1) {
            system("cls"); // clears the screen
            cout << "TO DO LIST - " << version << endl;
            cout << endl << endl;

            for (it = todo.begin();it != todo.end();it++) {

                string completed = it->isCompleted() ? "done" : "not done"; //ternary operator to check completed;


                cout << it->getID() << " | " << it->getDiscription() << " | " << completed << endl;
            }
            if (todo.empty()) { //for empty
                cout << "Add your files" << endl;
            }
            //menu
            cout << endl << endl;
            cout << "[a]dd work" << endl;
            cout << "[c]omplete a work" << endl;
            cout << "[d]elete work" << endl;
            cout << "[x]delete all tasks" << endl;
            cout << "[q]uit" << endl;
            

            cout << "Choice: ";
            cin >> input_option; // to capture user key to add or remove work

            if (input_option == 'q') {
                cout << "bye" << endl;
                break;
            }
            else if (input_option == 'c') {
                cout << "Enter work's id: ";
                if(!(cin >> input_id)) throw runtime_error("invalid");   // not int fix
                bool found = false;
                for (it = todo.begin();it != todo.end();it++){
                    if (input_id == it->getID()) {
                        found = true;
                        it->setCompleted(true);
                        savetasks(todo);
                        break;
                    }
                }
                if (!found){  // id not found fix 
                    cout << "ID not found!"<<endl;
                    system("pause");
                }
            }
            else if (input_option == 'a') {
                cout << "ADD new disciption: ";
                cin.clear();
                cin.ignore();
                getline(cin, input_disc);
                if (input_disc.find_first_not_of(" \t\n") == string::npos) { // empty disc fix
                    cout << "Enter a valid description!" << endl;
                    system("pause");
                    continue;
                }
                int new_id;  // checking weather that id exists 
                bool exists;
                do {
                    new_id = rand() % 100 + 1;
                    exists = false;

                    for (it = todo.begin();it != todo.end();it++) {
                        if (it->getID() == new_id) {
                            exists = true;
                            break;
                        }
                    }

                } while (exists);


                TODO new_item;
                new_item.create(input_disc,new_id);
                todo.push_back(new_item);
                savetasks(todo);
            }
            else if (input_option == 'd') {
                cout << "Enter id of the work you wanna delete: ";
                if (!(cin >> input_id)) throw runtime_error("invalid");   // not int fix

                bool found = false;

                for (it = todo.begin();it != todo.end();it++) {
                    if (it->getID() == input_id) {
                        todo.erase(it);
                        savetasks(todo);
                        found = true;
                        break;
                    }
                }
                if (!found) {
                    cout << "Work not found!";
                    system("pause");
                }

            }
            else if (input_option == 'x') {
                int alert;
                cout << "DO YOU WANT TO CLEAR ALL TASKS??    YES[1]   NO[0] " <<endl;
                cin >> alert;
                if (alert == 1) {
                    todo.clear();
                    savetasks(todo);
                }
            }
            else {
                if (input_option != 'a' && input_option != 'c' && input_option != 'q' && input_option!='d' && input_option!='x') {  // other char fix
                    cout << "invalid option!"<<endl;
                    system("pause"); // pauses system waits for a key
                    continue;
                }
            }
        }
    }
    catch (exception &e) {
        cout << e.what();
    }
    return 0;
}

// Run program: Ctrl + F5 or Debug > Start Without Debugging menu
// Debug program: F5 or Debug > Start Debugging menu

// Tips for Getting Started: 
//   1. Use the Solution Explorer window to add/manage files
//   2. Use the Team Explorer window to connect to source control
//   3. Use the Output window to see build output and other messages
//   4. Use the Error List window to view errors
//   5. Go to Project > Add New Item to create new code files, or Project > Add Existing Item to add existing code files to the project
//   6. In the future, to open this project again, go to File > Open > Project and select the .sln file
