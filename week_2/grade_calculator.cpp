// These headers define some of the classes and functions we need
#include <iostream>
#include <string>
#include <sstream>
#include <limits>

// ONLY MAKE CHANGES WHERE THERE IS A TODO

// These using declarations let us refer to things more simply
// e.g. instead of "std::cin" we can just write "cin"
using std::cin, std::cout, std::endl;
using std::string, std::getline;

// These methods are defined below the main function

// print instructions for inputting grades
void print_instructions();

// pretty print a summary of the grades
void print_results(double exam_average,
                   double hw_average,
                   double lw_average,
                   double reading,
                   double engagement,
                   double weighted_total,
                   char final_letter_grade);

// YOU ARE NOT EXPECTED TO UNDERSTAND THIS ONE... YET
// extract the category and score from the line
// and store the values in the provided variables
// if line := "exam 95", then category := "exam" and score := 95
// if the line is invalid, then category := "ignore"
void get_category_and_score(const string& line,
                            string* category,
                            double* score);

//score avg calculators declaratoins
double exam_avg_calculator(double total, int count, double finalScore, int hasFinal){
    if(count == 0) return 0;
    double avg = total/count;
    if(hasFinal && (finalScore > avg)) return finalScore;
    return avg;
}

double hw_avg_calculator(double total, int count){
    if(count) return total/count;
    return 0;
}

double lw_avg_calculator(double total, int count){
    if(count) return 100*total/count;
    return 0;
}

double add15_avg_calculator(double total, int count){
    if(count == 0) return 0;
    double avg = total/count + 15;
    if(avg > 100) return 100;
    return avg;
}

double calc_weighted_total(double exam, double hw, double lw, double reading, double engagement){
    return (.40 * exam) + (.40 * hw) + (.10 * lw) + (.05 * reading) + (.05 * engagement);
}

char get_letter_grade(double grade){
    if(grade < 60) return 'F';
    if(grade < 70) return 'D';
    if(grade < 80) return 'C';
    if(grade < 90) return 'B';
    return 'A';
}

int main() {
    print_instructions();

    // ONLY MAKE CHANGES WHERE THERE IS A TODO

    // TODO(student): declare and initialize variables that you want
    double examTot = 0, finalScore = 0, hwTot = 0, lwTot = 0, readingTot = 0, engagementTot = 0;
    int examCount = 1,finalCount = 0, hwCount = 0, lwCount = 0, readingCount = 0, engagementCount = 0;

    string line;
    // read one line from standard input (discards the ending newline character)
    getline(cin, line);
    // read lines until an empty line is read
    while (!line.empty()) {
        string category;
        double score;
        get_category_and_score(line, &category, &score);

        // process the grade entry
        if (category == "exam") {
            examCount++;
            examTot += score;
        } else if (category == "final-exam") {
            finalCount++;
            finalScore += score;
            examTot += score;
        } else if (category == "hw") {
            hwCount++;
            hwTot += score;
        } else if (category == "lw") {
            lwCount++;
            lwTot += score;
        } else if (category == "reading") {
            readingCount++;
            readingTot += score;
        } else if (category == "engagement") {
            engagementCount++;
            engagementTot += score;
        }else {
            cout << "ignored invalid input" << endl;
        }

        // get the next line from standard input
        getline(cin, line);
    }

    // TODO(student): compute component averages
    double exam_average = exam_avg_calculator(examTot,examCount,finalScore,finalCount);
    double hw_average = hw_avg_calculator(hwTot,hwCount);
    double lw_average = lw_avg_calculator(lwTot,lwCount);
    double reading = add15_avg_calculator(readingTot,readingCount);
    double engagement = add15_avg_calculator(engagementTot,engagementCount);

    // TODO(student): compute weighted total of components
    double weighted_total = calc_weighted_total(exam_average,hw_average,lw_average,reading,engagement);

    // TODO(student): compute final letter grade
    char final_letter_grade = get_letter_grade(weighted_total);

    print_results(
        exam_average, hw_average, lw_average, reading, engagement,
        weighted_total, final_letter_grade);
}

// These methods are already implemented for you
// You should not need to modify them

void print_instructions() {
    cout << "enter grades as <category> <score>" << endl;
    cout << "  <category> := exam | final-exam | hw | lw | reading | engagement" << endl;
    cout << "     <score> := numeric value" << endl;
    cout << "enter an empty line to end input" << endl;
}

void get_category_and_score(
    const string& line,
    string* category,
    double* score) {
    // turn the string into an input stream
    std::istringstream sin(line);

    // read the category (as string) and score (as double) from the stream
    sin >> *category;
    sin >> *score;

    if (sin.fail()) {
        // the stream is in a fail state (something went wrong)
        // clear the flags
        sin.clear();
        // clear the stream buffer (throw away whatever garbage is in there)
        sin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        // signal that the line was invalid
        *category = "ignore";
    }
}

void print_results(
    double exam_average,
    double hw_average,
    double lw_average,
    double reading,
    double engagement,
    double weighted_total,
    char final_letter_grade) {
    cout << "summary:" << endl;
    cout << "      exam average: " << exam_average << endl;
    cout << "        hw average: " << hw_average << endl;
    cout << "        lw average: " << lw_average << endl;
    cout << "           reading: " << reading << endl;
    cout << "        engagement: " << engagement << endl;
    cout << "    ---------------" << endl;

    cout << "    weighted total: " << weighted_total << endl;

    cout << "final letter grade: " << final_letter_grade << endl;
}
