#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
using namespace std;

// (a) Global constants
const int MAX_TEAS = 20;
const double SIMILAR_STRENGTH = 0.75;
const string TEA_FILE = "tea.txt";
const string BLEND_FILE = "blends.txt";

// (b) Tea class
class Tea
{
public:
    Tea();
    Tea(string name, bool herbal, double strength);

    double getStrength() const;
    void setStrength(double strength);

    string getName() const;
    bool isHerbal() const;

    bool input(istream& in = cin);
    void output(ostream& out = cout) const;

    bool isSimilar(const Tea& other) const;
    Tea operator+(const Tea& other) const;

private:
    string name;
    bool herbal;
    double strength;
};

Tea::Tea()
{
    name = "";
    herbal = false;
    strength = 0;
}

Tea::Tea(string name, bool herbal, double strength)
{
    this->name = name;
    this->herbal = herbal;
    setStrength(strength);
}

double Tea::getStrength() const
{
    return strength;
}

void Tea::setStrength(double strength)
{
    if (strength >= 1 && strength <= 5)
        this->strength = strength;
    else
        this->strength = 1;
}

string Tea::getName() const
{
    return name;
}

bool Tea::isHerbal() const
{
    return herbal;
}

bool Tea::input(istream& in)
{
    double s;

    if (in >> name >> herbal >> s)
    {
        setStrength(s);
        return true;
    }

    return false;
}

void Tea::output(ostream& out) const
{
    out << name << " " << herbal << " " << strength << endl;
}

bool Tea::isSimilar(const Tea& other) const
{
    return (herbal == other.herbal &&
            fabs(strength - other.strength) <= SIMILAR_STRENGTH);
}

Tea Tea::operator+(const Tea& other) const
{
    string blendName = name + "+" + other.name;
    double blendStrength = (strength + other.strength) / 2.0;
    bool blendHerbal = herbal && other.herbal;

    return Tea(blendName, blendHerbal, blendStrength);
}

// (c) Read tea information from the file into the array
int readTeas(istream& fin, Tea teas[])
{
    int count = 0;

    while (count < MAX_TEAS && teas[count].input(fin))
    {
        count++;
    }

    return count;
}

// (d) Display all teas that are similar to the favourite
void outputSimilar(const Tea teas[], int numTeas, const Tea& favourite)
{
    cout << "Teas similar to " << favourite.getName() << ":" << endl;

    for (int i = 0; i < numTeas; i++)
    {
        if (favourite.isSimilar(teas[i]))
        {
            teas[i].output();
        }
    }

    cout << endl;
}

// Create blends using the base tea and all other non-herbal teas
void outputBlends(ostream& out, const Tea teas[], int numTeas, const Tea& base)
{
    for (int i = 0; i < numTeas; i++)
    {
        if (!teas[i].isHerbal() && teas[i].getName() != base.getName())
        {
            (base + teas[i]).output(out);
        }
    }
}

// (e) Main program
int main()
{
    ifstream fin(TEA_FILE.c_str());
    ofstream fout(BLEND_FILE.c_str());

    if (!fin || !fout)
    {
        cout << "Error opening file" << endl;
        return 1;
    }

    Tea teas[MAX_TEAS];
    int numTeas = readTeas(fin, teas);

    Tea morning("Earl_Grey", false, 3);
    Tea afternoon("Peppermint", true, 2);

    outputSimilar(teas, numTeas, morning);
    outputSimilar(teas, numTeas, afternoon);

    outputBlends(fout, teas, numTeas, morning);
    
	fin.close();
    fout.close();

    cout << "Earl Grey blends written to " << BLEND_FILE << endl;

    return 0;
}

/* Output

Teas similar to Earl_Grey:
Earl_Grey 0 3
Jasmine_Green 0 3

Teas similar to Peppermint:
Peppermint 1 2
Orange_Passionfruit 1 2
Kiwi_Lime 1 2

Earl Grey blends written to blends.txt

--------------------------------
Process exited after 0.1479 seconds with return value 0
Press any key to continue . . .

*/
