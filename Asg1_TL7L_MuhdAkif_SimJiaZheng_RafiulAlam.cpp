
/********************************************
Course: TCP1101 Programming Fundamentals
Assignment: Part 2 (merged)
Session : T2220
Lab Class Code: TL7L / TT7L
Members:
 - 1211104636, Muhammad Akif bin Azmy
 - 1211105932, Sim Jia Zheng
 - 1221304321, Rafiul Alam
********************************************/

#include <algorithm>
#include <cmath>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

struct DataSet
{
    vector<string> columnNames;
    vector<string> columnTypes;
    vector<vector<string>> dataRows;
};

DataSet activeData;
int numColumns = 0;
int numRows = 0;

void syncDimensions()
{
    numColumns = static_cast<int>(activeData.columnNames.size());
    numRows = static_cast<int>(activeData.dataRows.size());
}

string toLowerCopy(const string &input)
{
    string out = input;
    transform(out.begin(), out.end(), out.begin(), [](unsigned char c) { return static_cast<char>(tolower(c)); });
    return out;
}

string trim(const string &input)
{
    size_t start = input.find_first_not_of(" \t\r\n");
    size_t end = input.find_last_not_of(" \t\r\n");
    if (start == string::npos || end == string::npos)
    {
        return "";
    }
    return input.substr(start, end - start + 1);
}

vector<string> splitCSV(const string &line)
{
    vector<string> parts;
    string part;
    stringstream ss(line);
    while (getline(ss, part, ','))
    {
        parts.push_back(part);
    }
    return parts;
}

bool ensureLoaded()
{
    if (activeData.columnNames.empty())
    {
        cout << "No data loaded. Use `load <filename>` first." << endl;
        return false;
    }
    return true;
}

int colIndex(const string &columnName)
{
    for (int i = 0; i < numColumns; ++i)
    {
        if (activeData.columnNames[i] == columnName)
        {
            return i;
        }
    }
    cout << "Column '" << columnName << "' not found." << endl;
    return -1;
}

bool extractColumnIntsByIndex(int idx, vector<int> &values, bool silent = false)
{
    if (!ensureLoaded())
    {
        return false;
    }
    if (idx < 0 || idx >= numColumns)
    {
        if (!silent)
        {
            cout << "Column index out of range." << endl;
        }
        return false;
    }

    values.clear();
    for (size_t r = 0; r < activeData.dataRows.size(); ++r)
    {
        if (idx >= static_cast<int>(activeData.dataRows[r].size()))
        {
            if (!silent)
            {
                cout << "Row " << r + 1 << " missing data for column '" << activeData.columnNames[idx] << "'." << endl;
            }
            return false;
        }
        try
        {
            values.push_back(stoi(activeData.dataRows[r][idx]));
        }
        catch (...)
        {
            if (!silent)
            {
                cout << "Non-numeric value '" << activeData.dataRows[r][idx] << "' in column '" << activeData.columnNames[idx] << "'." << endl;
            }
            return false;
        }
    }
    return true;
}

bool extractColumnInts(const string &columnName, vector<int> &values, bool silent = false)
{
    int idx = colIndex(columnName);
    if (idx < 0)
    {
        return false;
    }
    return extractColumnIntsByIndex(idx, values, silent);
}

bool loadData(const string &filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Failed to open file: " << filename << endl;
        return false;
    }

    DataSet loaded;
    string line;
    int declaredColumns = 0;
    int declaredRows = 0;

    if (!getline(file, line) || line.empty())
    {
        cout << "Invalid file format (missing column count)." << endl;
        return false;
    }
    try
    {
        declaredColumns = stoi(line);
    }
    catch (...)
    {
        cout << "Invalid column count in file." << endl;
        return false;
    }

    if (!getline(file, line) || line.empty())
    {
        cout << "Invalid file format (missing row count)." << endl;
        return false;
    }
    try
    {
        declaredRows = stoi(line);
    }
    catch (...)
    {
        cout << "Invalid row count in file." << endl;
        return false;
    }

    if (!getline(file, line))
    {
        cout << "Invalid file format (missing column names)." << endl;
        return false;
    }
    loaded.columnNames = splitCSV(line);

    if (!getline(file, line))
    {
        cout << "Invalid file format (missing column types)." << endl;
        return false;
    }
    loaded.columnTypes = splitCSV(line);

    while (getline(file, line))
    {
        if (!line.empty())
        {
            loaded.dataRows.push_back(splitCSV(line));
        }
    }

    activeData = move(loaded);
    syncDimensions();

    if (declaredColumns != numColumns)
    {
        cout << "Warning: declared " << declaredColumns << " columns but read " << numColumns << "." << endl;
    }
    if (declaredRows != numRows)
    {
        cout << "Warning: declared " << declaredRows << " rows but read " << numRows << "." << endl;
    }

    cout << "Loaded " << numRows << " rows and " << numColumns << " columns from " << filename << "." << endl;
    return true;
}

bool storeData(const string &filename)
{
    if (!ensureLoaded())
    {
        return false;
    }
    syncDimensions();

    ofstream file(filename);
    if (!file)
    {
        cout << "Failed to create file: " << filename << endl;
        return false;
    }

    file << numColumns << '\n';
    file << numRows << '\n';

    for (int i = 0; i < numColumns; ++i)
    {
        file << activeData.columnNames[i];
        if (i + 1 < numColumns)
        {
            file << ",";
        }
    }
    file << '\n';

    if (!activeData.columnTypes.empty())
    {
        for (int i = 0; i < static_cast<int>(activeData.columnTypes.size()); ++i)
        {
            file << activeData.columnTypes[i];
            if (i + 1 < static_cast<int>(activeData.columnTypes.size()))
            {
                file << ",";
            }
        }
        file << '\n';
    }
    else
    {
        file << '\n';
    }

    for (const auto &row : activeData.dataRows)
    {
        for (int i = 0; i < numColumns; ++i)
        {
            if (i < static_cast<int>(row.size()))
            {
                file << row[i];
            }
            if (i + 1 < numColumns)
            {
                file << ",";
            }
        }
        file << '\n';
    }

    cout << "Data stored successfully to " << filename << "." << endl;
    return true;
}

bool cloneData(const string &originalFile, const string &newFile)
{
    ifstream src(originalFile, ios::binary);
    if (!src)
    {
        cout << "Failed to open file: " << originalFile << endl;
        return false;
    }
    ofstream dst(newFile, ios::binary);
    if (!dst)
    {
        cout << "Failed to create file: " << newFile << endl;
        return false;
    }

    dst << src.rdbuf();
    cout << "Cloned " << originalFile << " to " << newFile << "." << endl;
    return true;
}

bool convertHTML(const string &inputFilename, const string &outputFilename)
{
    ifstream input(inputFilename);
    if (!input)
    {
        cout << "Failed to open file: " << inputFilename << endl;
        return false;
    }
    ofstream output(outputFilename);
    if (!output)
    {
        cout << "Failed to create file: " << outputFilename << endl;
        return false;
    }

    output << "<html><body><table>" << endl;

    string line;
    while (getline(input, line))
    {
        output << "<tr>";
        string value;
        stringstream ss(line);
        while (getline(ss, value, ','))
        {
            output << "<td>" << value << "</td>";
        }
        output << "</tr>" << endl;
    }

    output << "</table></body></html>" << endl;
    cout << "HTML written to " << outputFilename << "." << endl;
    return true;
}

bool generateHTML(const string &outputFilename)
{
    if (!ensureLoaded())
    {
        return false;
    }

    ofstream output(outputFilename);
    if (!output)
    {
        cout << "Failed to create file: " << outputFilename << endl;
        return false;
    }

    output << "<html><body><table>" << endl;
    output << "<tr><td>" << numColumns << "</td></tr>" << endl;
    output << "<tr><td>" << numRows << "</td></tr>" << endl;

    output << "<tr>";
    for (const auto &columnName : activeData.columnNames)
    {
        output << "<td>" << columnName << "</td>";
    }
    output << "</tr>" << endl;

    output << "<tr>";
    for (const auto &columnType : activeData.columnTypes)
    {
        output << "<td>" << columnType << "</td>";
    }
    output << "</tr>" << endl;

    for (const auto &row : activeData.dataRows)
    {
        output << "<tr>";
        for (const auto &value : row)
        {
            output << "<td>" << value << "</td>";
        }
        output << "</tr>" << endl;
    }

    output << "</table></body></html>" << endl;
    cout << "HTML written to " << outputFilename << "." << endl;
    return true;
}

template <typename T>
T minValue(const vector<T> &values)
{
    return *min_element(values.begin(), values.end());
}

template <typename T>
T maxValue(const vector<T> &values)
{
    return *max_element(values.begin(), values.end());
}

double median(vector<int> values)
{
    if (values.empty())
    {
        return 0.0;
    }
    sort(values.begin(), values.end());
    size_t mid = values.size() / 2;
    if (values.size() % 2 == 0)
    {
        return (values[mid - 1] + values[mid]) / 2.0;
    }
    return values[mid];
}

double mean(const vector<int> &values)
{
    if (values.empty())
    {
        return 0.0;
    }
    double total = accumulate(values.begin(), values.end(), 0.0);
    return total / static_cast<double>(values.size());
}

double variance(const vector<int> &values)
{
    if (values.size() <= 1)
    {
        return 0.0;
    }
    double m = mean(values);
    double sum = 0.0;
    for (int v : values)
    {
        double diff = v - m;
        sum += diff * diff;
    }
    return sum / static_cast<double>(values.size());
}

double stdv(const vector<int> &values)
{
    return sqrt(variance(values));
}

vector<int> add(const vector<int> &vec1, const vector<int> &vec2)
{
    vector<int> res;
    size_t count = min(vec1.size(), vec2.size());
    res.reserve(count);
    for (size_t i = 0; i < count; ++i)
    {
        res.push_back(vec1[i] + vec2[i]);
    }
    return res;
}

vector<int> sub(const vector<int> &vec1, const vector<int> &vec2)
{
    vector<int> res;
    size_t count = min(vec1.size(), vec2.size());
    res.reserve(count);
    for (size_t i = 0; i < count; ++i)
    {
        res.push_back(vec2[i] - vec1[i]);
    }
    return res;
}

double corr(const vector<int> &vec1, const vector<int> &vec2)
{
    if (vec1.size() != vec2.size() || vec1.empty())
    {
        return 0.0;
    }
    double mean1 = mean(vec1);
    double mean2 = mean(vec2);

    double covariance = 0.0;
    for (size_t i = 0; i < vec1.size(); ++i)
    {
        covariance += (vec1[i] - mean1) * (vec2[i] - mean2);
    }

    double stdv1 = stdv(vec1);
    double stdv2 = stdv(vec2);

    if (stdv1 == 0.0 || stdv2 == 0.0)
    {
        return 0.0;
    }
    return covariance / (static_cast<double>(vec1.size()) * stdv1 * stdv2);
}

void regression(const vector<int> &vec1, const vector<int> &vec2)
{
    if (vec1.size() != vec2.size() || vec1.size() < 2)
    {
        cout << "Need at least two paired values for regression." << endl;
        return;
    }

    double mean1 = mean(vec1);
    double mean2 = mean(vec2);

    double numerator = 0.0;
    double denominator = 0.0;
    for (size_t i = 0; i < vec1.size(); ++i)
    {
        numerator += (vec1[i] - mean1) * (vec2[i] - mean2);
        denominator += pow(vec1[i] - mean1, 2);
    }

    if (denominator == 0.0)
    {
        cout << "Cannot compute regression when x has zero variance." << endl;
        return;
    }

    double slope = numerator / denominator;
    double intercept = mean2 - slope * mean1;

    cout << fixed << setprecision(4);
    cout << "Linear Regression Line: y = (" << slope << ")x + " << intercept << endl;
}

void show()
{
    if (!ensureLoaded())
    {
        return;
    }

    for (const auto &columnName : activeData.columnNames)
    {
        cout << columnName << "\t";
    }
    cout << endl;
    for (const auto &columnType : activeData.columnTypes)
    {
        cout << columnType << "\t";
    }
    cout << endl;
    for (const auto &row : activeData.dataRows)
    {
        for (const auto &value : row)
        {
            cout << value << "\t";
        }
        cout << endl;
    }
}

void showColumn(const string &columnName)
{
    if (!ensureLoaded())
    {
        return;
    }
    int idx = colIndex(columnName);
    if (idx < 0)
    {
        return;
    }

    cout << columnName << endl;
    for (const auto &row : activeData.dataRows)
    {
        if (idx < static_cast<int>(row.size()))
        {
            cout << row[idx] << endl;
        }
    }
}

void titles()
{
    if (!ensureLoaded())
    {
        return;
    }
    for (const auto &title : activeData.columnNames)
    {
        cout << title << "\t";
    }
    cout << endl;
}

void report()
{
    if (!ensureLoaded())
    {
        return;
    }

    cout << "--------------------------------------------------" << endl
         << "                      Report                      " << endl;

    cout << "|Column\t\t|";
    for (const auto &name : activeData.columnNames)
    {
        cout << name << "\t";
    }
    cout << "|" << endl;

    auto printStat = [&](const string &label, auto statFn, int precision)
    {
        cout << "|" << label << "\t|";
        for (int i = 0; i < numColumns; ++i)
        {
            vector<int> data;
            if (extractColumnIntsByIndex(i, data, true) && !data.empty())
            {
                cout << fixed << setprecision(precision) << statFn(data) << "\t";
            }
            else
            {
                cout << "--\t";
            }
        }
        cout << "|" << endl;
    };

    printStat("min", [](const vector<int> &d) { return static_cast<double>(minValue(d)); }, 0);
    printStat("max", [](const vector<int> &d) { return static_cast<double>(maxValue(d)); }, 0);
    printStat("median", [](const vector<int> &d) { return median(d); }, 2);
    printStat("mean", [](const vector<int> &d) { return mean(d); }, 2);
    printStat("variance", [](const vector<int> &d) { return variance(d); }, 4);
    printStat("std dev", [](const vector<int> &d) { return stdv(d); }, 4);

    cout << "--------------------------------------------------" << endl;
}

void rowsCmd()
{
    syncDimensions();
    cout << numRows << endl;
}

void columnsCmd()
{
    syncDimensions();
    cout << numColumns << endl;
}

void vhisto(const string &columnName)
{
    vector<int> columnValues;
    if (!extractColumnInts(columnName, columnValues))
    {
        return;
    }

    vector<string> labels;
    labels.reserve(activeData.dataRows.size());
    for (const auto &row : activeData.dataRows)
    {
        labels.push_back(!row.empty() ? row[0] : "");
    }

    for (size_t i = 0; i < columnValues.size(); ++i)
    {
        string label = (i < labels.size()) ? labels[i] : to_string(i + 1);
        cout << label << ": ";
        for (int j = 0; j < columnValues[i]; ++j)
        {
            cout << "x";
        }
        cout << endl;
    }

    int max_width = columnValues.empty() ? 0 : *max_element(columnValues.begin(), columnValues.end());
    cout << "X-axis: ";
    for (int i = 0; i <= max_width; ++i)
    {
        cout << i << " ";
    }
    cout << endl;
}

void hhisto(const string &columnName)
{
    vector<int> columnValues;
    if (!extractColumnInts(columnName, columnValues))
    {
        return;
    }

    vector<string> labels;
    labels.reserve(activeData.dataRows.size());
    for (const auto &row : activeData.dataRows)
    {
        labels.push_back(!row.empty() ? row[0] : "");
    }

    int max_value = columnValues.empty() ? 0 : *max_element(columnValues.begin(), columnValues.end());

    for (int i = max_value; i >= 0; --i)
    {
        cout << setw(2) << i << " | ";
        for (int value : columnValues)
        {
            cout << (value >= i ? "x " : "  ");
        }
        cout << endl;
    }
    cout << "---------------------------------------" << endl;
    cout << "    ";
    for (const auto &label : labels)
    {
        cout << label << " ";
    }
    cout << endl;
}

vector<int> sortColumnData(const string &columnName)
{
    vector<int> data;
    if (!extractColumnInts(columnName, data))
    {
        return {};
    }
    sort(data.begin(), data.end());
    return data;
}

vector<string> readManualFile()
{
    vector<string> lines;
    ifstream manual("manual.txt");
    string line;
    while (getline(manual, line))
    {
        lines.push_back(line);
    }
    return lines;
}

void help(const string &topic = "")
{
    vector<string> lines = readManualFile();
    if (lines.empty())
    {
        cout << "manual file not found" << endl;
        return;
    }

    if (topic.empty())
    {
        for (const auto &line : lines)
        {
            cout << line << endl;
        }
        return;
    }

    string loweredTopic = toLowerCopy(topic);
    for (size_t i = 0; i < lines.size(); ++i)
    {
        string line = trim(lines[i]);
        size_t pos = line.find(':');
        string name = trim(pos == string::npos ? line : line.substr(0, pos));
        if (toLowerCopy(name) == loweredTopic)
        {
            cout << lines[i] << endl;
            if (i + 1 < lines.size())
            {
                cout << lines[i + 1] << endl;
            }
            return;
        }
    }
    cout << "Command '" << topic << "' not found in manual." << endl;
}

void man(const string &topic)
{
    help(topic);
}

void oddrows()
{
    if (!ensureLoaded())
    {
        return;
    }
    for (int i = 1; i < numRows; i += 2)
    {
        for (const auto &data : activeData.dataRows[i])
        {
            cout << data << "\t";
        }
        cout << endl;
    }
}

void evenrows()
{
    if (!ensureLoaded())
    {
        return;
    }
    for (int i = 0; i < numRows; i += 2)
    {
        for (const auto &data : activeData.dataRows[i])
        {
            cout << data << "\t";
        }
        cout << endl;
    }
}

bool isPrime(int n)
{
    if (n <= 1)
    {
        return false;
    }
    for (int i = 2; i * i <= n; ++i)
    {
        if (n % i == 0)
        {
            return false;
        }
    }
    return true;
}

void primes(const string &columnName)
{
    vector<int> data;
    if (!extractColumnInts(columnName, data))
    {
        return;
    }

    for (int value : data)
    {
        if (isPrime(value))
        {
            cout << value << endl;
        }
    }
}

void deleteOccurrence(const string &columnName, const string &value)
{
    if (!ensureLoaded())
    {
        return;
    }
    int idx = colIndex(columnName);
    if (idx < 0)
    {
        return;
    }

    size_t before = activeData.dataRows.size();
    auto &rows = activeData.dataRows;
    rows.erase(remove_if(rows.begin(), rows.end(), [&](const vector<string> &row)
                        { return idx < static_cast<int>(row.size()) && row[idx] == value; }),
               rows.end());
    syncDimensions();
    cout << "Deleted " << (before - rows.size()) << " rows where " << columnName << " = " << value << "." << endl;
}

void deleteRow(int rowIndexZeroBased)
{
    if (!ensureLoaded())
    {
        return;
    }
    if (rowIndexZeroBased < 0 || rowIndexZeroBased >= numRows)
    {
        cout << "Row out of range." << endl;
        return;
    }
    activeData.dataRows.erase(activeData.dataRows.begin() + rowIndexZeroBased);
    syncDimensions();
    cout << "Row " << rowIndexZeroBased + 1 << " deleted." << endl;
}

void deleteColumn(const string &columnName)
{
    if (!ensureLoaded())
    {
        return;
    }
    int idx = colIndex(columnName);
    if (idx < 0)
    {
        return;
    }

    activeData.columnNames.erase(activeData.columnNames.begin() + idx);
    if (idx < static_cast<int>(activeData.columnTypes.size()))
    {
        activeData.columnTypes.erase(activeData.columnTypes.begin() + idx);
    }
    for (auto &row : activeData.dataRows)
    {
        if (idx < static_cast<int>(row.size()))
        {
            row.erase(row.begin() + idx);
        }
    }
    syncDimensions();
    cout << "Column '" << columnName << "' deleted." << endl;
}

void insertRow(const vector<string> &values)
{
    if (!ensureLoaded())
    {
        return;
    }
    if (static_cast<int>(values.size()) != numColumns)
    {
        cout << "Expected " << numColumns << " values, got " << values.size() << "." << endl;
        return;
    }
    activeData.dataRows.push_back(values);
    syncDimensions();
    cout << "Row inserted." << endl;
}

void replaceValue(const string &oldValue, const string &newValue)
{
    if (!ensureLoaded())
    {
        return;
    }
    size_t replacements = 0;
    for (auto &row : activeData.dataRows)
    {
        for (auto &cell : row)
        {
            if (cell == oldValue)
            {
                cell = newValue;
                ++replacements;
            }
        }
    }
    cout << "Replaced " << replacements << " occurrence(s)." << endl;
}

void replaceValue(const string &columnName, const string &oldValue, const string &newValue)
{
    if (!ensureLoaded())
    {
        return;
    }
    int idx = colIndex(columnName);
    if (idx < 0)
    {
        return;
    }

    size_t replacements = 0;
    for (auto &row : activeData.dataRows)
    {
        if (idx < static_cast<int>(row.size()) && row[idx] == oldValue)
        {
            row[idx] = newValue;
            ++replacements;
        }
    }
    cout << "Replaced " << replacements << " occurrence(s) in column '" << columnName << "'." << endl;
}

int main()
{
    cout << "Welcome to BSAI" << endl;

    string line;
    while (true)
    {
        cout << "$ ";
        if (!getline(cin, line))
        {
            break;
        }

        istringstream iss(line);
        string command;
        if (!(iss >> command))
        {
            continue;
        }

        if (command == "load")
        {
            string filename;
            if (iss >> filename)
            {
                loadData(filename);
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "store")
        {
            string filename;
            if (iss >> filename)
            {
                storeData(filename);
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "clone")
        {
            string originalFile, newFile;
            if (iss >> originalFile >> newFile)
            {
                cloneData(originalFile, newFile);
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "html")
        {
            string file1, file2;
            if (iss >> file1)
            {
                if (iss >> file2)
                {
                    convertHTML(file1, file2);
                }
                else
                {
                    generateHTML(file1);
                }
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "min")
        {
            string columnName;
            if (iss >> columnName)
            {
                vector<int> data;
                if (extractColumnInts(columnName, data))
                {
                    cout << columnName << endl;
                    cout << minValue(data) << endl;
                }
            }
            else
            {
                if (!ensureLoaded())
                {
                    continue;
                }
                cout << "\t";
                for (const auto &name : activeData.columnNames)
                {
                    cout << name << "\t";
                }
                cout << endl
                     << "min\t";
                for (int i = 0; i < numColumns; ++i)
                {
                    vector<int> data;
                    if (extractColumnIntsByIndex(i, data, true) && !data.empty())
                    {
                        cout << minValue(data) << "\t";
                    }
                    else
                    {
                        cout << "--\t";
                    }
                }
                cout << endl;
            }
        }
        else if (command == "max")
        {
            string columnName;
            if (iss >> columnName)
            {
                vector<int> data;
                if (extractColumnInts(columnName, data))
                {
                    cout << columnName << endl;
                    cout << maxValue(data) << endl;
                }
            }
            else
            {
                if (!ensureLoaded())
                {
                    continue;
                }
                cout << "\t";
                for (const auto &name : activeData.columnNames)
                {
                    cout << name << "\t";
                }
                cout << endl
                     << "max\t";
                for (int i = 0; i < numColumns; ++i)
                {
                    vector<int> data;
                    if (extractColumnIntsByIndex(i, data, true) && !data.empty())
                    {
                        cout << maxValue(data) << "\t";
                    }
                    else
                    {
                        cout << "--\t";
                    }
                }
                cout << endl;
            }
        }
        else if (command == "median")
        {
            string columnName;
            if (iss >> columnName)
            {
                vector<int> data;
                if (extractColumnInts(columnName, data))
                {
                    cout << columnName << endl;
                    cout << fixed << setprecision(2) << median(data) << endl;
                }
            }
            else
            {
                if (!ensureLoaded())
                {
                    continue;
                }
                cout << "\t";
                for (const auto &name : activeData.columnNames)
                {
                    cout << name << "\t";
                }
                cout << endl
                     << "median\t";
                for (int i = 0; i < numColumns; ++i)
                {
                    vector<int> data;
                    if (extractColumnIntsByIndex(i, data, true) && !data.empty())
                    {
                        cout << fixed << setprecision(2) << median(data) << "\t";
                    }
                    else
                    {
                        cout << "--\t";
                    }
                }
                cout << endl;
            }
        }
        else if (command == "mean")
        {
            string columnName;
            if (iss >> columnName)
            {
                vector<int> data;
                if (extractColumnInts(columnName, data))
                {
                    cout << columnName << endl;
                    cout << fixed << setprecision(2) << mean(data) << endl;
                }
            }
            else
            {
                if (!ensureLoaded())
                {
                    continue;
                }
                cout << "\t";
                for (const auto &name : activeData.columnNames)
                {
                    cout << name << "\t";
                }
                cout << endl
                     << "mean\t";
                for (int i = 0; i < numColumns; ++i)
                {
                    vector<int> data;
                    if (extractColumnIntsByIndex(i, data, true) && !data.empty())
                    {
                        cout << fixed << setprecision(2) << mean(data) << "\t";
                    }
                    else
                    {
                        cout << "--\t";
                    }
                }
                cout << endl;
            }
        }
        else if (command == "variance")
        {
            string columnName;
            if (iss >> columnName)
            {
                vector<int> data;
                if (extractColumnInts(columnName, data))
                {
                    cout << columnName << endl;
                    cout << fixed << setprecision(4) << variance(data) << endl;
                }
            }
            else
            {
                if (!ensureLoaded())
                {
                    continue;
                }
                cout << "\t";
                for (const auto &name : activeData.columnNames)
                {
                    cout << name << "\t";
                }
                cout << endl
                     << "variance\t";
                for (int i = 0; i < numColumns; ++i)
                {
                    vector<int> data;
                    if (extractColumnIntsByIndex(i, data, true) && !data.empty())
                    {
                        cout << fixed << setprecision(4) << variance(data) << "\t";
                    }
                    else
                    {
                        cout << "--\t";
                    }
                }
                cout << endl;
            }
        }
        else if (command == "stdv")
        {
            string columnName;
            if (iss >> columnName)
            {
                vector<int> data;
                if (extractColumnInts(columnName, data))
                {
                    cout << columnName << endl;
                    cout << fixed << setprecision(4) << stdv(data) << endl;
                }
            }
            else
            {
                if (!ensureLoaded())
                {
                    continue;
                }
                cout << "\t";
                for (const auto &name : activeData.columnNames)
                {
                    cout << name << "\t";
                }
                cout << endl
                     << "stdv\t";
                for (int i = 0; i < numColumns; ++i)
                {
                    vector<int> data;
                    if (extractColumnIntsByIndex(i, data, true) && !data.empty())
                    {
                        cout << fixed << setprecision(4) << stdv(data) << "\t";
                    }
                    else
                    {
                        cout << "--\t";
                    }
                }
                cout << endl;
            }
        }
        else if (command == "add")
        {
            string column1, column2;
            if (iss >> column1 >> column2)
            {
                vector<int> data1, data2;
                if (extractColumnInts(column1, data1) && extractColumnInts(column2, data2))
                {
                    vector<int> vec = add(data1, data2);
                    cout << column1 << " + " << column2 << endl;
                    for (int value : vec)
                    {
                        cout << value << endl;
                    }
                }
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "sub")
        {
            string column1, column2;
            if (iss >> column1 >> column2)
            {
                vector<int> data1, data2;
                if (extractColumnInts(column1, data1) && extractColumnInts(column2, data2))
                {
                    vector<int> vec = sub(data1, data2);
                    cout << column2 << " - " << column1 << endl;
                    for (int value : vec)
                    {
                        cout << value << endl;
                    }
                }
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "corr")
        {
            string column1, column2;
            if (iss >> column1 >> column2)
            {
                vector<int> data1, data2;
                if (extractColumnInts(column1, data1) && extractColumnInts(column2, data2))
                {
                    cout << fixed << setprecision(4) << corr(data1, data2) << endl;
                }
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "regression")
        {
            string column1, column2;
            if (iss >> column1 >> column2)
            {
                vector<int> data1, data2;
                if (extractColumnInts(column1, data1) && extractColumnInts(column2, data2))
                {
                    regression(data1, data2);
                }
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "show")
        {
            string columnName;
            if (iss >> columnName)
            {
                showColumn(columnName);
            }
            else
            {
                show();
            }
        }
        else if (command == "titles")
        {
            titles();
        }
        else if (command == "report")
        {
            report();
        }
        else if (command == "rows")
        {
            rowsCmd();
        }
        else if (command == "columns")
        {
            columnsCmd();
        }
        else if (command == "vhisto")
        {
            string columnName;
            if (iss >> columnName)
            {
                vhisto(columnName);
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "hhisto")
        {
            string columnName;
            if (iss >> columnName)
            {
                hhisto(columnName);
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "sort")
        {
            string columnName;
            if (iss >> columnName)
            {
                vector<int> vec = sortColumnData(columnName);
                for (int value : vec)
                {
                    cout << value << endl;
                }
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "help")
        {
            help();
        }
        else if (command == "man")
        {
            string subCommand, subCommand2;
            if (iss >> subCommand)
            {
                if (iss >> subCommand2)
                {
                    man(subCommand + " " + subCommand2);
                }
                else
                {
                    man(subCommand);
                }
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "oddrows")
        {
            oddrows();
        }
        else if (command == "evenrows")
        {
            evenrows();
        }
        else if (command == "primes")
        {
            string columnName;
            if (iss >> columnName)
            {
                primes(columnName);
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "delete")
        {
            string subCommand;
            if (!(iss >> subCommand))
            {
                cout << "missing parameter" << endl;
                continue;
            }

            string lowered = toLowerCopy(subCommand);
            if (lowered == "occurrence" || lowered == "occurence")
            {
                string columnName, value;
                if (iss >> columnName >> value)
                {
                    deleteOccurrence(columnName, value);
                }
                else
                {
                    cout << "missing parameter" << endl;
                }
            }
            else if (lowered == "row")
            {
                int rowIndex;
                if (iss >> rowIndex)
                {
                    deleteRow(rowIndex - 1);
                }
                else
                {
                    cout << "missing parameter" << endl;
                }
            }
            else if (lowered == "column")
            {
                string columnName;
                if (iss >> columnName)
                {
                    deleteColumn(columnName);
                }
                else
                {
                    cout << "missing parameter" << endl;
                }
            }
            else
            {
                cout << "Invalid delete command." << endl;
            }
        }
        else if (command == "insert")
        {
            string subCommand;
            if (!(iss >> subCommand))
            {
                cout << "missing parameter" << endl;
                continue;
            }

            if (toLowerCopy(subCommand) == "row")
            {
                vector<string> values;
                string value;
                while (iss >> value)
                {
                    values.push_back(value);
                }
                insertRow(values);
            }
            else
            {
                cout << "Invalid insert command." << endl;
            }
        }
        else if (command == "replace")
        {
            vector<string> args;
            string arg;
            while (iss >> arg)
            {
                args.push_back(arg);
            }

            if (args.size() == 2)
            {
                replaceValue(args[0], args[1]);
            }
            else if (args.size() == 3)
            {
                replaceValue(args[0], args[1], args[2]);
            }
            else
            {
                cout << "missing parameter" << endl;
            }
        }
        else if (command == "exit")
        {
            break;
        }
        else
        {
            cout << "Invalid command. Please try again" << endl;
        }
    }

    return 0;
}
