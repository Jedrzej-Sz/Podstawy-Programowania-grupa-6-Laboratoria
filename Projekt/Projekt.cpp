#include <cmath>
#include <cstdlib>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <string>
using namespace std;

#define MAX_HISTORY_RECORDS 100
#define SCREEN_CLEAR "\033[?2J\033[0;0H"

struct population {
  int susceptible;
  int infected;
  int recovered;
};

struct population_history {
  int susceptible[MAX_HISTORY_RECORDS + 1];
  int infected[MAX_HISTORY_RECORDS + 1];
  int recovered[MAX_HISTORY_RECORDS + 1];
  int days[MAX_HISTORY_RECORDS + 1];

  int beforeSusceptible[MAX_HISTORY_RECORDS];
  int beforeInfected[MAX_HISTORY_RECORDS];
  int beforeRecovered[MAX_HISTORY_RECORDS];
};

struct infection_progress {
  int peopleRecovered[MAX_HISTORY_RECORDS];
  int peopleInfected[MAX_HISTORY_RECORDS];
  double infRate[MAX_HISTORY_RECORDS];
  double recRate[MAX_HISTORY_RECORDS];
};

void add_to_history(population *Population);
void showPopulation(population *Population);
void randomly_simulate_days(population *Population, double infectionRate,
                            double recoveryRate);
int Menu();
void printAllHistory();
void modify_history_record();
void delete_record();
void simulateDay(population *Population, double infectionRate,
                 double recoveryRate, infection_progress *InfectionProgress);
void changeParameters(double *infectionRate, double *recoveryRate);
bool checkPopulation(population *Population);
bool convertToInteger(const string &text, int &result);
bool convertToDouble(const string &text, double &result);
int readInteger(const string &prompt);
double readDouble(const string &prompt);
void showHistory();

population_history PopulationHistory;
infection_progress InfectionProgress;

int day = 0;
int historyCount = 0;

int main() {
  population Population;
  Population.susceptible = 80;
  Population.infected = 10;
  Population.recovered = 10;

  add_to_history(&Population);

  double infectionRate = 0.2;
  double recoveryRate = 0.1;

  int choice;
  bool loop = true;

  srand(static_cast<unsigned int>(time(0)));

  while (loop) {
    cout << SCREEN_CLEAR;

    showPopulation(&Population);
    choice = Menu();

    switch (choice) {
    case 1: {
      population before = Population;
      simulateDay(&Population, infectionRate, recoveryRate, &InfectionProgress);
      if (!checkPopulation(&Population))
        break;
      day++;
      if (historyCount < MAX_HISTORY_RECORDS) {
        PopulationHistory.beforeSusceptible[historyCount] = before.susceptible;
        PopulationHistory.beforeInfected[historyCount] = before.infected;
        PopulationHistory.beforeRecovered[historyCount] = before.recovered;
        add_to_history(&Population);
        historyCount++;
      } else {
        cout << "WARNING: The day was simulated, but it was NOT added to history.\n"
             << "The history is full. Delete a record to make room." << endl;
        string dummy;
        getline(cin, dummy);
      }
      break;
    }
    case 2:
      changeParameters(&infectionRate, &recoveryRate);
      break;
    case 3:
      showHistory();
      break;
    case 4:
      delete_record();
      break;
    case 5:
      modify_history_record();
      break;
    case 6:
      randomly_simulate_days(&Population, infectionRate, recoveryRate);
      break;
    case -1:
      loop = false;
      break;
    default:
      cout << "Wrong option!\n";
      string dummy;
      getline(cin, dummy);
      break;
    }
  }

  return 0;
}

void showPopulation(population *Population) {
  cout << "Day: " << day << endl;
  cout << "Susceptible: " << Population->susceptible << endl;
  cout << "Infected: " << Population->infected << endl;
  cout << "Recovered: " << Population->recovered << endl;
  cout << "Total: "
       << Population->susceptible + Population->infected + Population->recovered
       << endl;
}

int Menu() {
  return readInteger(
      "=== Epidemic Simulator ===\n"
      "1. Simulate next day\n"
      "2. Change model parameters\n"
      "3. Show simulation history\n"
      "4. Delete a history record\n"
      "5. Modify a history record\n"
      "6. Randomly simulate days\n"
      "-1. Exit\n"
      "Your choice: ");
}

void simulateDay(population *Population, double infectionRate,
                 double recoveryRate, infection_progress *InfectionProgress) {
  int newInfected = floor(Population->infected * infectionRate);
  int newRecovered = floor(Population->infected * recoveryRate);
  if (newInfected > Population->susceptible)
    newInfected = Population->susceptible;
  if (newRecovered > Population->infected)
    newRecovered = Population->infected;

  Population->susceptible -= newInfected;
  Population->infected += newInfected;
  Population->infected -= newRecovered;
  Population->recovered += newRecovered;

  if (historyCount < MAX_HISTORY_RECORDS) {
    InfectionProgress->peopleInfected[historyCount] = newInfected;
    InfectionProgress->peopleRecovered[historyCount] = newRecovered;
    InfectionProgress->infRate[historyCount] = infectionRate;
    InfectionProgress->recRate[historyCount] = recoveryRate;
  }
}

void changeParameters(double *infectionRate, double *recoveryRate) {
  double newInf = readDouble("Enter infection rate (0-1): ");
  double newRec = readDouble("Enter recovery rate (0-1): ");
  if (newInf >= 0 && newRec >= 0 && newInf <= 1 && newRec <= 1) {
    *infectionRate = newInf;
    *recoveryRate = newRec;
    cout << "Parameters updated." << endl;
  } else {
    cout << "Invalid parameters, press Enter to continue" << endl;
  }
  string dummy;
  getline(cin, dummy);
}

bool checkPopulation(population *Population) {
  int total =
      Population->infected + Population->susceptible + Population->recovered;
  return (total == 100 && Population->susceptible >= 0 &&
          Population->infected >= 0 && Population->recovered >= 0);
}

void add_to_history(population *Population) {
  int idx = (day == 0) ? 0 : historyCount + 1;
  PopulationHistory.days[idx] = day;
  PopulationHistory.infected[idx] = Population->infected;
  PopulationHistory.recovered[idx] = Population->recovered;
  PopulationHistory.susceptible[idx] = Population->susceptible;
}

void showHistory() {
  cout << SCREEN_CLEAR;
  int filterChoice = readInteger(
      "=== History filter ===\n"
      "1. Days with new infections\n"
      "2. Days with recoveries\n"
      "3. Days without any changes\n"
      "4. Show all history\n"
      "Your choice: ");

  if (filterChoice < 1 || filterChoice > 4) {
    cout << "Wrong option!\n";
    string dummy;
    getline(cin, dummy);
    return;
  }

  cout << SCREEN_CLEAR;
  cout << setw(4) << "No." << setw(6) << "Day" << setw(6) << "S" << setw(6)
       << "I" << setw(6) << "R" << setw(16) << "New infections" << setw(12)
       << "Recoveries" << setw(11) << "Inf. rate" << setw(11) << "Rec. rate"
       << endl;

  bool anyPrinted = false;

  if (filterChoice == 4) {
    cout << setw(4) << "-" << setw(6) << PopulationHistory.days[0] << setw(6)
         << PopulationHistory.susceptible[0] << setw(6)
         << PopulationHistory.infected[0] << setw(6)
         << PopulationHistory.recovered[0] << setw(16) << "-" << setw(12) << "-"
         << setw(11) << "-" << setw(11) << "-" << endl;
    anyPrinted = true;
  }

  for (int i = 0; i < historyCount; i++) {
    int newInf = InfectionProgress.peopleInfected[i];
    int newRec = InfectionProgress.peopleRecovered[i];

    bool match = false;
    if (filterChoice == 1 && newInf > 0) match = true;
    else if (filterChoice == 2 && newRec > 0) match = true;
    else if (filterChoice == 3 && newInf == 0 && newRec == 0) match = true;
    else if (filterChoice == 4) match = true;

    if (match) {
      cout << setw(4) << (i + 1) << setw(6) << PopulationHistory.days[i + 1]
           << setw(6) << PopulationHistory.susceptible[i + 1] << setw(6)
           << PopulationHistory.infected[i + 1] << setw(6)
           << PopulationHistory.recovered[i + 1] << setw(16) << newInf
           << setw(12) << newRec << setw(11) << fixed << setprecision(2)
           << InfectionProgress.infRate[i] << setw(11)
           << InfectionProgress.recRate[i] << endl;
      anyPrinted = true;
    }
  }
  cout.unsetf(ios::fixed);

  if (!anyPrinted) {
    cout << "No data for the selected filter." << endl;
  }

  cout << "\nHistory displayed, press enter to return";
  string dummy;
  getline(cin, dummy);
}

void printAllHistory() {
  cout << setw(4) << "No." << setw(6) << "Day" << setw(6) << "S" << setw(6)
       << "I" << setw(6) << "R" << setw(16) << "New infections" << setw(12)
       << "Recoveries" << setw(11) << "Inf. rate" << setw(11) << "Rec. rate"
       << endl;

  cout << setw(4) << "-" << setw(6) << PopulationHistory.days[0] << setw(6)
       << PopulationHistory.susceptible[0] << setw(6)
       << PopulationHistory.infected[0] << setw(6)
       << PopulationHistory.recovered[0] << setw(16) << "-" << setw(12) << "-"
       << setw(11) << "-" << setw(11) << "-" << endl;

  for (int i = 0; i < historyCount; i++) {
    cout << setw(4) << (i + 1) << setw(6) << PopulationHistory.days[i + 1]
         << setw(6) << PopulationHistory.susceptible[i + 1] << setw(6)
         << PopulationHistory.infected[i + 1] << setw(6)
         << PopulationHistory.recovered[i + 1] << setw(16)
         << InfectionProgress.peopleInfected[i] << setw(12)
         << InfectionProgress.peopleRecovered[i] << setw(11) << fixed
         << setprecision(2) << InfectionProgress.infRate[i] << setw(11)
         << InfectionProgress.recRate[i] << endl;
  }
  cout.unsetf(ios::fixed);
}

void delete_record() {
  cout << SCREEN_CLEAR;
  if (historyCount == 0) {
    cout << "History is empty. Nothing to delete.\n";
    string dummy;
    getline(cin, dummy);
    return;
  }

  printAllHistory();
  int recNo = readInteger("\nEnter record number to delete (1 - " +
                          to_string(historyCount) + "): ");

  if (recNo < 1 || recNo > historyCount) {
    cout << "Invalid record number.\n";
    string dummy;
    getline(cin, dummy);
    return;
  }

  int idx = recNo - 1;
  for (int i = idx; i < historyCount - 1; i++) {
    PopulationHistory.days[i + 1] = PopulationHistory.days[i + 2];
    PopulationHistory.susceptible[i + 1] = PopulationHistory.susceptible[i + 2];
    PopulationHistory.infected[i + 1] = PopulationHistory.infected[i + 2];
    PopulationHistory.recovered[i + 1] = PopulationHistory.recovered[i + 2];

    PopulationHistory.beforeSusceptible[i] = PopulationHistory.beforeSusceptible[i + 1];
    PopulationHistory.beforeInfected[i] = PopulationHistory.beforeInfected[i + 1];
    PopulationHistory.beforeRecovered[i] = PopulationHistory.beforeRecovered[i + 1];
    InfectionProgress.peopleInfected[i] = InfectionProgress.peopleInfected[i + 1];
    InfectionProgress.peopleRecovered[i] = InfectionProgress.peopleRecovered[i + 1];
    InfectionProgress.infRate[i] = InfectionProgress.infRate[i + 1];
    InfectionProgress.recRate[i] = InfectionProgress.recRate[i + 1];
  }

  historyCount--;
  cout << "Record deleted.\n";
  string dummy;
  getline(cin, dummy);
}

void modify_history_record() {
  cout << SCREEN_CLEAR;
  if (historyCount == 0) {
    cout << "History is empty. Nothing to modify.\n";
    string dummy;
    getline(cin, dummy);
    return;
  }

  printAllHistory();
  int recNo = readInteger("\nEnter record number to modify (1 - " +
                          to_string(historyCount) + "): ");

  if (recNo < 1 || recNo > historyCount) {
    cout << "Invalid record number.\n";
    string dummy;
    getline(cin, dummy);
    return;
  }

  double newInf = readDouble("Enter new infection rate (0-1): ");
  double newRec = readDouble("Enter new recovery rate (0-1): ");

  if (newInf < 0 || newInf > 1 || newRec < 0 || newRec > 1) {
    cout << "Invalid parameters.\n";
    string dummy;
    getline(cin, dummy);
    return;
  }

  int idx = recNo - 1;
  population tempPop;
  tempPop.susceptible = PopulationHistory.beforeSusceptible[idx];
  tempPop.infected = PopulationHistory.beforeInfected[idx];
  tempPop.recovered = PopulationHistory.beforeRecovered[idx];

  int savedHistoryCount = historyCount;
  historyCount = idx;
  simulateDay(&tempPop, newInf, newRec, &InfectionProgress);
  historyCount = savedHistoryCount;

  PopulationHistory.susceptible[idx + 1] = tempPop.susceptible;
  PopulationHistory.infected[idx + 1] = tempPop.infected;
  PopulationHistory.recovered[idx + 1] = tempPop.recovered;

  cout << "Record modified.\n";
  string dummy;
  getline(cin, dummy);
}

void randomly_simulate_days(population *Population, double infectionRate,
                            double recoveryRate) {
  cout << SCREEN_CLEAR;
  int freeSlots = MAX_HISTORY_RECORDS - historyCount;
  if (freeSlots <= 0) {
    cout << "History is full. No free slots available.\n";
    string dummy;
    getline(cin, dummy);
    return;
  }

  int daysToSim = readInteger("How many random days to simulate? ");

  if (daysToSim <= 0) {
    cout << "Number of days must be positive.\n";
    string dummy;
    getline(cin, dummy);
    return;
  }

  if (daysToSim > freeSlots) {
    string answer;
    while (true) {
      cout << "There is not enough space in history.\n"
           << "Generate only the available number of days? (y/n): ";
      getline(cin, answer);
      if (answer == "y" || answer == "Y") {
        daysToSim = freeSlots;
        break;
      } else if (answer == "n" || answer == "N") {
        cout << "Operation cancelled.\n";
        string dummy;
        getline(cin, dummy);
        return;
      }
      cout << "Please enter y or n.\n";
    }
  }

  for (int i = 0; i < daysToSim; i++) {
    double randInf = static_cast<double>(rand() % 101) / 100.0;
    double randRec = static_cast<double>(rand() % 101) / 100.0;

    population before = *Population;
    simulateDay(Population, randInf, randRec, &InfectionProgress);
    if (!checkPopulation(Population))
      break;
    day++;
    PopulationHistory.beforeSusceptible[historyCount] = before.susceptible;
    PopulationHistory.beforeInfected[historyCount] = before.infected;
    PopulationHistory.beforeRecovered[historyCount] = before.recovered;
    add_to_history(Population);
    historyCount++;
  }

  cout << daysToSim << " random day(s) simulated.\n";
  string dummy;
  getline(cin, dummy);
}

bool convertToInteger(const string &text, int &result) {
  if (text.empty()) return false;
  try {
    size_t pos = 0;
    int val = stoi(text, &pos);
    if (pos != text.length()) return false;
    result = val;
    return true;
  } catch (...) {
    return false;
  }
}

bool convertToDouble(const string &text, double &result) {
  if (text.empty()) return false;
  try {
    size_t pos = 0;
    double val = stod(text, &pos);
    if (pos != text.length() || !isfinite(val)) return false;
    result = val;
    return true;
  } catch (...) {
    return false;
  }
}

int readInteger(const string &prompt) {
  string line;
  int val;
  while (true) {
    cout << prompt;
    getline(cin, line);
    if (convertToInteger(line, val)) return val;
    cout << "This does not look like a valid number. Please try again.\n";
  }
}

double readDouble(const string &prompt) {
  string line;
  double val;
  while (true) {
    cout << prompt;
    getline(cin, line);
    if (convertToDouble(line, val)) return val;
    cout << "This does not look like a valid number. Please try again.\n";
  }
}
