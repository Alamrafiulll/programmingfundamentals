/********************************************
Course: TCP1101 Programming Fundamentals
Assignment: Part 2
Session : T2220
Lab Class Code: TT7L
Group Leader:
ID & Name 1:1211104636, Muhammad Akif bin Azmy
Phone,Email:0129379899, 1211104636@student.mmu.edu.my

ID & Name 2:1221304321, Rafiul Alam
Phone,Email:0147370269, 1221304321@student.mmu.edu.my

ID & Name 3:1211105932, Sim Jia Zheng
Phone,Email:01158948269, 1211105932@student.mmu.edu.my
********************************************/

#include <bits/stdc++.h>
using namespace std;

struct DataPoint
{
    vector<string> columnNames;
    vector<string> columnTypes;
    vector<vector<string>> dataRows;
    vector<double> values;
};

vector<DataPoint> dataPoints;
DataPoint activeData;

int numColumns;
int numRows;

void loadData(const string& filename)
{
    ifstream file(filename);
    if (!file)
    {
        cout << "Failed to open file." << endl;
        return;
    }
    string line;
    getline(file, line);
    numColumns = stoi(line);

    getline(file, line);
    numRows = stoi(line);

    getline(file, line);
    istringstream iss(line);
    string columnName;
    while (getline(iss, columnName, ','))   
    {
        activeData.columnNames.push_back(columnName);
    }

    getline(file, line);
    istringstream iss2(line);
    string columnType;
    while (getline(iss2, columnType, ','))
    {
        activeData.columnTypes.push_back(columnType);
    }
    
    for (int i = 0; i < numRows; ++i)
    {
        getline(file, line);
        istringstream iss3(line);
        string value;
        vector<string>rowValues;
        while (getline(iss3, value, ','))
        {
            rowValues.push_back(value);
        }
        activeData.dataRows.push_back(rowValues);
    }
    cout << "File loaded successfully." << endl;
    file.close();
}

void storeData(const string& filename)
{
    ofstream file(filename);
    if (!file)
    {
        cout << "Failed to create file." << endl;
        return;
    }
    
    file << activeData.columnNames.size() << endl;
    file << activeData.dataRows.size() << endl;

    for (const auto& columnName : activeData.columnNames)
    {
        file << columnName << ",";
    }
    file.seekp(-1, ios_base::end);
    file << endl;

    for (const auto& columnType : activeData.columnTypes)
    {
        file << columnType << ",";
    }
    file.seekp(-1, ios_base::end);
    file << endl;

    for (const auto& row : activeData.dataRows)
    {
        for (const auto& value : row)
        {
            file << value << ",";
        }
        file.seekp(-1, ios_base::end);
        file << endl;
    }
    cout << "Data stored successfully." << endl;
    file.close();
}

void cloneData(const string& originalFile, const string& newFile)
{
    ifstream file(originalFile);
    if (!file)
    {
        cout << "Failed to open file." << endl;
        return;
    }
    ofstream newFileObj(newFile);
    if (!newFileObj)
    {
        cout << "Failed to create new file." << endl;
        file.close();
        return;
    }
    
    newFileObj << file.rdbuf();

    cout << "File cloned successfully." << endl;

    file.close();
    newFileObj.close();
}

void convertHTML(const string& inputFilename, const string& outputFilename)
{
    ifstream inputFile(inputFilename);
    if (!inputFile)
    {
        cout << "Faild to open file" << endl;
        return;
    }

    ofstream outputFile(outputFilename);
    if (!outputFile)
    {
        cout << "Failed to create file." << endl;
        inputFile.close();
        return;
    }

    outputFile << "<html><body><table>" << endl;

    string line;
    while (getline(inputFile, line))
    {
        istringstream iss(line);
        string value;
        outputFile << "<tr>";
        while (getline(iss, value , ','))
        {
            outputFile << "<td>" << value << "</td>";
        }
        outputFile << "</tr>" << endl;
    }
    outputFile << "</table></body></html>" << endl;

    cout << "HTML converted successfully" << endl;
    
    inputFile.close();
    outputFile.close();
}

void generateHTML(const string& outputFilename)
{
    ofstream outputFile(outputFilename);
    if (!outputFile)
    {
        cout << "Failed to create file." << endl;
        return;
    }

    outputFile << "<html><body><table>" << endl;

    string line;

    outputFile << "<tr><td>" << numColumns << "</td></tr>" << endl;
    outputFile << "<tr><td>" << numRows << "</td></tr>" << endl;
    outputFile << "<tr>";
    for (auto columnName : activeData.columnNames)
    {
        outputFile << "<td>" << columnName << "</td>";
    }
    outputFile << "</tr>" << endl;
    outputFile << "<tr>";
    for (auto columnType : activeData.columnTypes)
    {
        outputFile << "<td>" << columnType << "</td>";
    }
    outputFile << "</tr>" << endl;
    for (auto vec : activeData.dataRows)
    {
        outputFile << "<tr>";
        for (auto data : vec)
        {
            outputFile << "<td>" << data << "</td>";
        }
        outputFile << "</tr>" << endl;
    }

    outputFile << "</table></body></html>" << endl;

    cout << "HTML generated successfully" << endl;
    
    outputFile.close();
}



int colIndex(string columnName)
{
    vector<string> columns = activeData.columnNames;
    int columnIndex = -1;

    for (int i = 0; i<columns.size(); i++)
    {
        if(columns[i].compare(columnName) == 0)
        {
            columnIndex = i;
            return columnIndex;
        }
    }
    cout << "column name not matched"  << endl;
    return columnIndex;
}

vector<int> colVector(string columnName)
{
    vector<vector<string>> matrix = activeData.dataRows;
    int columnIndex = colIndex(columnName);
    vector<int> vec;

    for (int row = 0; row < numRows; row++)
    {
        vec.push_back(stoi(matrix[row][columnIndex]));
    }
    return vec;
}

int min(vector<int> vec)
{
    int min = vec[0];
    for (auto data : vec)
    {
        if (min > data)
        {
            min = data;
        }
    }
    return min;
}

int max(vector<int> vec)
{
    int max = vec[0];
    for (auto data : vec)
    {
        if (max < data)
        {
            max = data;
        }
    }
    return max;
}

double median(vector<int> vec)
{
	sort(vec.begin(), vec.end());
	double med = 0;
	if (numRows % 2 == 0)
	{
		med = (vec[numRows/2] + vec[(numRows/2)-1]) / 2.0;
	}
	else
	{
		med = vec[(numRows-1)/2];
	}
	return med;
}

double mean(vector<int> vec)
{
	double sum = 0;
	for (auto data : vec)
	{
		sum += data;
	}
	double mean = sum / numRows;
	return mean;
}

double variance(vector<int> vec)
{
    double mea = mean(vec);
    double sum = 0;

    for (auto data : vec)
    {
        sum += pow((data - mea), 2);
    }
    double varianc = sum / numRows;
    return varianc;
}

double stdv(vector<int> vec)
{
    double var = variance(vec);
    return sqrt(var);
}

vector<int> add(vector<int> vec1, vector<int> vec2)
{
    vector<int> res;
    for (int i=0; i < numRows; i++)
    {
        res.push_back(vec1[i] + vec2[i]);
    }
    return res;
}

vector<int> sub(vector<int> vec1, vector<int> vec2)
{
    vector<int> res;
    for (int i=0; i < numRows; i++)
    {
        res.push_back(vec2[i] - vec1[i]);
    }
    return res;
}

double corr(vector<int> vec1, vector<int> vec2)
{

    double mean1 = mean(vec1);
    double mean2 = mean(vec2);

    double covariance = 0;
    for (int i=0; i < numRows; i++)
    {
        covariance += (vec1[i] - mean1) * (vec2[i] - mean2);
    }

    double stdv1 = stdv(vec1);
    double stdv2 = stdv(vec2);
    double correlation = covariance / ((numRows) * stdv1 * stdv2);
    return correlation;
}

void regression(vector<int> vec1, vector<int> vec2)
{
    double mean1 = mean(vec1);
    double mean2 = mean(vec2);

    // Calculate the numerator and denominator of the slope
    double numerator = 0;
    double denominator = 0;
    for (int i = 0; i < numRows; i++) {
        numerator += (vec1[i] - mean1) * (vec2[i] - mean2);
        denominator += pow(vec1[i] - mean1, 2);
    }

    // Calculate the slope and intercept
    double slope = numerator / denominator;
    double intercept = mean2 - slope * mean1;

    cout << fixed << setprecision(4);
    cout << "Linear Regression Line Formula: y = (" << slope << ")x + " << intercept << endl;
}



void show()
{
    cout << numColumns << endl;
    cout << numRows << endl;
    for (auto columnName : activeData.columnNames)
    {
        cout << columnName << "\t";
    }
    cout << endl;
    for (auto columnType : activeData.columnTypes)
    {
        cout << columnType << "\t";
    }
    cout << endl;
    for (auto dataRow : activeData.dataRows)
    {
        for (auto data : dataRow)
        {
            cout << data << "\t";
        }
        cout << endl;
    }
}

void showColumn(string columnName)
{
    vector<int> vec = colVector(columnName);

    cout << columnName << endl;
    for (auto data : vec)
    {
        cout << data << endl;
    }
}

void titles()
{
    vector<string> titles = activeData.columnNames;
    for (auto title : titles)
    {
        cout << title <<  "\t";
    }
    cout << endl;
}

void report()
{
    cout << "--------------------------------------------------" << endl
         << "                      Report                      " << endl
         << "|\t\t|-------------------------\t|" << endl
         << "|Column\t\t|";
    for (int i=1; i < numColumns; i++)
    {
        string columnName = activeData.columnNames[i];
        cout << columnName << "\t";
    }
    cout << "|" << endl << "|\t\t|-------------------------\t|" << endl
         << "|min\t\t|";
    for (int i=1; i < numColumns; i++)
    {
        vector<int> data = colVector(activeData.columnNames[i]);
        int minimum = min(data);
        cout << minimum << "\t";
    }
    cout << "|"<< endl << "|\t\t|-------------------------\t|" << endl
         << "|max\t\t|";
    for (int i=1; i < numColumns; i++)
    {
        vector<int> data = colVector(activeData.columnNames[i]);
        int maximum = max(data);
        cout << maximum << "\t";
    }
    cout << "|"<< endl << "|\t\t|-------------------------\t|" << endl
         << "|median\t\t|";
    for (int i=1; i < numColumns; i++)
    {
        vector<int> data = colVector(activeData.columnNames[i]);
        double med = median(data);
        cout << med << "\t";
    }
    cout << "|"<< endl << "|\t\t|-------------------------\t|" << endl
         << "|mean\t\t|";
    for (int i=1; i < numColumns; i++)
    {
        vector<int> data = colVector(activeData.columnNames[i]);
        double mea = mean(data);
        cout << mea << "\t";
    }
    cout << "|"<< endl << "|\t\t|-------------------------\t|" << endl
         << "|variance\t|";
    for (int i=1; i < numColumns; i++)
    {
        vector<int> data = colVector(activeData.columnNames[i]);
        double varianc = variance(data);
        cout << setprecision(4);
        cout << varianc << "\t";
    }
    cout << "|"<< endl << "|\t\t|-------------------------\t|" << endl
         << "|standard\t|";
    for (int i=1; i < numColumns; i++)
    {
        vector<int> data = colVector(activeData.columnNames[i]);
        double std = stdv(data);
        cout << setprecision(4);
        cout << std << "\t";
    }
    cout << "|"<< endl <<  "|deviation\t|-------------------------\t|" << endl << endl
         << "--------------------------------------------------" << endl;
}

void rows()
{
    cout << numRows << endl;
}

void columns()
{
    cout << numColumns << endl;
}

void vhisto(string columnName)
{
    vector<vector<string>> matrix = activeData.dataRows;
    vector<int> columnValues;
    vector<string> student_id;

    int columnIndex = colIndex(columnName);

    if (columnIndex == -1) {
        cout << "Column name not found in the matrix." << endl;
        return;
    }

    // Extract column values and student IDs
    // y axis
    for (int i=0; i < numRows; i++)
    {
        columnValues.push_back(stoi(matrix[i][columnIndex]));
    }
    // x axis
    for (int i=0; i < numRows; i++)
    {
        student_id.push_back(matrix[i][0]);
    }

    // Determine the maximum width of bars
    int max_width = 0;
    for (int value : columnValues) {
        if (max_width < value) {
        max_width = value;
        }
    }

    // Output the histogram
    for (int i = 0; i < columnValues.size(); ++i) {
        cout << student_id[i] << ": ";
        for (int j = 0; j < columnValues[i]; ++j) {
        cout << "x ";
        }
        cout << '\n';
    }

    // Print the x-axis labels
    cout << "X-axis: ";
    for (int i = 0; i <= max_width; ++i) {
        cout << i << " ";
    }
    cout << '\n';
    return;
}

void hhisto(string columnName)
{
    vector<vector<string>> matrix = activeData.dataRows;
    vector<int> columnValues;
    vector<string> student_id;

    int columnIndex = colIndex(columnName);

    if (columnIndex == -1) {
        cout << "Column name not found in the matrix." << endl;
        return;
    }

    // Extract column values and student IDs
    // y axis
    for (int i=0; i < numRows; i++)
    {
        columnValues.push_back(stoi(matrix[i][columnIndex]));
    }
    // x axis
    for (int i=0; i < numRows; i++)
    {
        student_id.push_back(matrix[i][0]);
    }

    // max velue
    int max_value = *max_element(columnValues.begin(), columnValues.end());
  
    // Histogram
    for (int i = max_value; i >= 0; --i) {
        cout.width(2);
        cout << i << " | ";
  
        // Marking the values
        for (int j = 0; j < columnValues.size(); ++j) {
            if (columnValues[j] >= i) {
                cout << "x ";
            }
            else {
                cout << "  ";
            }
        }
        cout << endl;
    }
    cout << "---------------------------------------"
         << endl;
    cout << "    ";
  
    // x axis
    for (int i = 0; i < student_id.size(); ++i) {
        cout << student_id[i] << " ";
    }
    cout << '\n';
    return;
}


vector<int> sortColumn(vector<int> vec)
{
    sort(vec.begin(), vec.end());
    return vec;
}

void man(string command)
{
    if (command == "load")
    {
        cout<<"Load : Reads the files named filename and parses its contents and stores into arrays or vectors"<<endl
            <<"Format : Load data.csv"<<endl<<endl;
    }
    else if (command == "store")
    {
        cout<<"Store : save the active array or vector into a csv formated file with the namefile"<<endl 
            <<"Format : store data.csv"<<endl <<endl;
    }
    else if (command == "clone")
    {
        cout<<"Clone : Creat a copy of file 1 and name it file 2"<<endl
            <<"Format : data2.csv"<<endl<<endl;
    }
    else if (command == "html")
    {
        cout<<"html : generates an html document for the loded data and store it in a file data.html"<<endl
            <<"Format : html data.html"<<endl<<endl

            <<"html : the program should read the a.csv file convert into html table"<<endl
            <<"Format : html a.csv data.html"<<endl<<endl;
    }
    else if (command == "min")
    {
        cout<<"Min : Reads from csv file and shows minimum of all columns and also shows names"<<endl
            <<"Format : min (name of column)"<<endl<<endl;
    }
    else if (command == "max")
    {
        cout<<"Max : Reads from csv file and shows maximum of all columns and also shows names"<<endl
            <<"Format : max (name of column)"<<endl<<endl;
    }
    else if (command == "median")
    {
        cout<<"Median : Reads from csv file and shows medians of number columns"<<endl
            <<"Format : median (name of column)"<<endl<<endl;
    }
    else if (command == "mean")
    {
        cout<<"Mean : Reads from csv file and shows means of all columns"<<endl
            <<"Format : mean (name of column)"<<endl<<endl;
    }
    else if (command == "variance")
    {
        cout<<"Variance : Reads from csv file and shows variance of all columns"<<endl
            <<"Format : variance (name of column)"<<endl<<endl;
    }
    else if (command == "stdv")
    {
        cout<<"Standard Deviation : Reads from csv file and shows standered deviation of all columns"<<endl
            <<"Format : stdv (name of column)"<<endl<<endl;
    }
    else if (command == "add")
    {
        cout<<"Add : Reads from csv file and shows a column resulted from adding the two columns"<<endl
            <<"Format : add (name of two column)"<<endl<<endl;
    }
    else if (command == "sub")
    {
        cout<<"Sub : Reads from csv file and shows a column resulted from subtracting the two columns"<<endl
            <<"Format : sub (name of two column)"<<endl<<endl;
    }
    else if (command == "corr")
    {
        cout<<"Pearson Correlation : Computes the correlation between two columns using Pearson correlation"<<endl
            <<"Format : corr (name of two column)"<<endl<<endl;
    }
    else if (command == "regression")
    {
        cout<<"Regression : Compute the linear regression line formula for a selected column (regression estimates the best straight line to summarize the association of data)."<<endl
            <<"Format : regression (name of two column)"<<endl<<endl;
    }
    else if (command == "show"){
        cout<<"Show : Reads from csv file and shows columns(needs to specify column)"<<endl
            <<"Format : show (name of column)"<<endl<<endl;
    }
    else if (command == "titles")
    {
        cout<<"Titles : show the titles of all the columns for the file."<<endl
            <<"Format : titles (name of column)"<<endl<<endl;
    }
    else if (command == "report")
    {
        cout<<"Report : shows a report that shows all the statistics for all the columns."<<endl
            <<"Format : report (name of column)"<<endl<<endl;
    }
    else if (command == "rows")
    {
        cout<<"Rows : shows number of rows loaded."<<endl
            <<"Format : rows (name of column)"<<endl<<endl;
    }
    else if (command == "columns")
    {
        cout<<"Columns : shows number of columns."<<endl
            <<"Format : columns (name of column)"<<endl<<endl;
    }

    else if (command == "vhisto")
    {
        cout<<"Vertical Histogram : show histogram of specific columns(Frequency of the data is the y axis)."<<endl
            <<"Format : vhisto (name of column)"<<endl<<endl;
    }
    else if (command == "hhisto")
    {
        cout<<"Horizontal Histogram : show histogram of specific columns(Frequency of the data is the x axis.)."<<endl
            <<"Format : hhisto (name of column)"<<endl<<endl;
    }

    else if (command == "sort")
    {
        cout<<"Sort : sorts data from specified column."<<endl
            <<"Format : sort (name of column)"<<endl<<endl;
    }
    else if (command == "help")
    {
        cout<<"Help : shows the user how to use the program."<<endl
            <<"Format : help"<<endl<<endl;
    }    
    else if (command == "man")
    {
        cout<<"Manual : shows the command info and format"<<endl
            <<"Format : man (name of command)"<<endl<<endl;
    }
    else if (command == "oddrows")
    {
        cout<<"Oddrows : shows odd rows."<<endl
            <<"Format : oddrows"<<endl<<endl;
    }
    else if (command == "evenrows")
    {
        cout<<"Evenrows : shows even rows."<<endl
            <<"Format : evenrows"<<endl<<endl;
    }
    else if (command == "primes")
    {
        cout<<"Primes : shows prime numbers of specified columns."<<endl
            <<"Format : primes (name of column)"<<endl<<endl;
    }
    else if (command == "delete occurrence")
    {
        cout<<"Delete occurrence : deletes every rows of selected row number from column."<<endl
            <<"Format : delete occurrence (name of column and number of row)"<<endl<<endl;
    }
    else if (command == "delete row")
    {
        cout<<"Delete row : deletes specific row."<<endl
            <<"Format : delete row (name of column and select a number from row)"<<endl<<endl;
    }
    else if (command == "delete column")
    {
        cout<<"Delete column : deletes specific column."<<endl
            <<"Format : delete column (name of column)"<<endl<<endl;
    }
    else if (command == "insert row")
    {
        cout<<"Insert row : inserts data to specific row."<<endl
            <<"Format : insert row (name of column and select a number from row)"<<endl<<endl;
    }
    else if (command == "replace")
    {
        cout<<"Replace : replaces a data."<<endl
            <<"Format : replace (name of column and input data)"<<endl<<endl;
    }
    else
    {
        cout << "command not found in manual";
    }
}

void help()
{
    vector<string> commands = {
        "load","store","clone","html",
        "min","max","median","mean","variance","stdv","add","sub","corr","regression",
        "show","titles","report","rows","columns","vhisto","hhisto","sort","help","man","oddrows","evenrows","primes",
        "delete occurrence","delete row","delete column","insert row","replace"
    };
    for (auto command : commands)
    {
        man(command);
    }
}

void oddrows()
{
    vector<vector<string>> matrix;
    for (int i=1; i < numRows; i+=2)
    {
        matrix.push_back(activeData.dataRows[i]);
    }
    for (auto vec : matrix)
    {
        for (auto data : vec)
        {
            cout << data << "\t";
        }
        cout << endl;
    }
}

void evenrows()
{
    vector<vector<string>> matrix;
    for (int i=0; i < numRows; i+=2)
    {
        matrix.push_back(activeData.dataRows[i]);
    }
    for (auto vec : matrix)
    {
        for (auto data : vec)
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

    for (int i = 2; i * i <= n; i++)
    {
        if (n % i == 0)
            return false;
    }
    return true;
}

void primes(vector<int> vec)
{
    for (auto data : vec)
    {
        if (isPrime(data))
        {
            cout << data << endl;
        }
    }
}



void addDataPoint(const vector<double> &values)
{
    DataPoint newDataPoint;
    newDataPoint.values = values;
    dataPoints.push_back(newDataPoint);
}

void deleteOccurrence(const string &columnName, double value)
{
    for (auto it = dataPoints.begin(); it != dataPoints.end();)
    {
        bool deleted = false;
        for (const auto &val : it->values)
        {
            if (val == value)
            {
                it = dataPoints.erase(it);
                deleted = true;
                break;
            }
        }
        if (!deleted)
        {
            ++it;
        }
    }
}

void deleteRow(int rowIndex)
{
    if (rowIndex >= 0 && rowIndex < dataPoints.size())
    {
        dataPoints.erase(dataPoints.begin() + rowIndex);
    }
}

void deleteColumn(const string &columnName)
{
    int columnIndex = -1;
    for (const auto &dataPoint : dataPoints)
    {
        if (columnIndex < 0)
        {
            for (int i = 0; i < dataPoint.values.size(); ++i)
            {
                if (columnName == to_string(i + 1))
                {
                    columnIndex = i;
                    break;
                }
            }
        }
        else
        {
            break;
        }
    }
    if (columnIndex >= 0)
    {
        for (auto &dataPoint : dataPoints)
        {
            if (columnIndex < dataPoint.values.size())
            {
                dataPoint.values.erase(dataPoint.values.begin() + columnIndex);
            }
        }
    }
}

void insertRow(const vector<double> &values)
{
    if (!dataPoints.empty() && values.size() == dataPoints[0].values.size())
    {
        DataPoint newDataPoint;
        newDataPoint.values = values;
        dataPoints.push_back(newDataPoint);
    }
}

void replaceValue(const string &columnName, double oldValue, double newValue)
{
    int columnIndex = -1;
    for (const auto &dataPoint : dataPoints)
    {
        if (columnIndex < 0)
        {
            for (int i = 0; i < dataPoint.values.size(); ++i)
            {
                if (columnName == to_string(i + 1))
                {
                    columnIndex = i;
                    break;
                }
            }
        }
        else
        {
            break;
        }
    }
    if (columnIndex >= 0)
    {
        for (auto &dataPoint : dataPoints)
        {
            if (columnIndex < dataPoint.values.size())
            {
                if (dataPoint.values[columnIndex] == oldValue)
                {
                    dataPoint.values[columnIndex] = newValue;
                }
            }
        }
    }
}

int main()
{
    cout << "Muhd Akif bin Azmy, Rafiul Alam, Sim Jia Zheng" << endl << endl;
    
    string command;
    string line;
    
    while (true)
    {
        cout << "$ ";
        getline(cin, line);
        istringstream iss(line);

        if (iss >> command)
        {
            if (command == "load")
            {
                string filename;
                if (iss >> filename)
                    loadData(filename);
                else
                    cout << "missing parameter" << endl;
            }
            else if (command == "store")
            {
                string filename;
                if (iss >> filename)
                    storeData(filename);
                else
                    cout << "missing parameter" << endl;
            }
            else if (command == "clone")
            {
                string originalFile, newFile;
                if (iss >> originalFile >> newFile)
                    cloneData(originalFile, newFile);
                else
                    cout << "missing parameter" << endl;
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
                    cout << "missing parameter" << endl;
            }
            
            else if (command == "min")
            {
                string columnName;
                if (iss >> columnName)
                {
                    if (colIndex(columnName) != -1)
                    {
                        vector<int> data = colVector(columnName);
                        int minimum = min(data);
                        cout << columnName << endl;
                        cout << minimum << endl;
                    }
                }
                else
                {
                    for (int i=1; i < numColumns; i++)
                    {
                        string columnName = activeData.columnNames[i];
                        cout << columnName << "\t";
                    }
                    cout << endl;
                    for (int i=1; i < numColumns; i++)
                    {
                        vector<int> data = colVector(activeData.columnNames[i]);
                        int minimum = min(data);
                        cout << minimum << "\t";
                    }
                    cout << endl;
                }
            }
            else if (command == "max")
            {
                string columnName;

                if (iss >> columnName)
                {
                    if (colIndex(columnName) != -1)
                    {
                    vector<int> data = colVector(columnName);
                    int maximum = max(data);
                    cout << columnName << endl;
                    cout << maximum << endl;
                    }
                }
                else
                {
                    for (int i=1; i < numColumns; i++)
                    {
                        string columnName = activeData.columnNames[i];
                        cout << columnName << "\t";
                    }
                    cout << endl;
                    for (int i=1; i < numColumns; i++)
                    {
                        vector<int> data = colVector(activeData.columnNames[i]);
                        int maximum = max(data);
                        cout << maximum << "\t";
                    }
                    cout << endl;
                }
            }
            else if (command == "median")
            {
                string columnName;

                if (iss >> columnName)
                {
                    if (colIndex(columnName) != -1)
                    {
                        vector<int> data = colVector(columnName);
                        double med = median(data);
                        cout << columnName << endl;
                        cout << fixed << setprecision(2);
                        cout << med << endl;
                    }
                }
                else
                {
                    for (int i=1; i < numColumns; i++)
                    {
                        string columnName = activeData.columnNames[i];
                        cout << columnName << "\t";
                    }
                    cout << endl;
                    for (int i=1; i < numColumns; i++)
                    {
                        vector<int> data = colVector(activeData.columnNames[i]);
                        double med = median(data);
                        cout << fixed << setprecision(2);
                        cout << med << "\t";
                    }
                    cout << endl;
                }
            }
            else if (command == "mean")
            {

                string columnName;

                if (iss >> columnName)
                {
                    if (colIndex(columnName) != -1)
                    {
                        vector<int> data = colVector(columnName);
                        double mea = mean(data);
                        cout << columnName << endl;
                        cout << fixed << setprecision(2);
                        cout << mea << endl;
                    }
                }
                else
                {
                    for (int i=1; i < numColumns; i++)
                    {
                        string columnName = activeData.columnNames[i];
                        cout << columnName << "\t";
                    }
                    cout << endl;
                    for (int i=1; i < numColumns; i++)
                    {
                        vector<int> data = colVector(activeData.columnNames[i]);
                        double mea = mean(data);
                        cout << fixed << setprecision(2);
                        cout << mea << "\t";
                    }
                    cout << endl;
                }
            }
            else if (command == "variance")
            {
                string columnName;

                if (iss >> columnName)
                {
                    if (colIndex(columnName) != -1)
                    {
                        vector<int> data = colVector(columnName);
                        double varianc = variance(data);
                        cout << columnName << endl;
                        cout << fixed << setprecision(4);
                        cout << varianc << endl;
                    }
                }
                else
                {
                    for (int i=1; i < numColumns; i++)
                    {
                        string columnName = activeData.columnNames[i];
                        cout << columnName << "\t";
                    }
                    cout << endl;
                    for (int i=1; i < numColumns; i++)
                    {
                        vector<int> data = colVector(activeData.columnNames[i]);
                        double varianc = variance(data);
                        cout << fixed << setprecision(4);
                        cout << varianc << "\t";
                    }
                    cout << endl;
                }
            }
            else if (command == "stdv")
            {
                string columnName;

                if (iss >> columnName)
                {
                    if (colIndex(columnName) != -1)
                    {
                        vector<int> data = colVector(columnName);
                        double std = stdv(data);
                        cout << columnName << endl;
                        cout << fixed << setprecision(4);
                        cout << std << endl;
                    }
                }
                else
                {
                    for (int i=1; i < numColumns; i++)
                    {
                        string columnName = activeData.columnNames[i];
                        cout << columnName << "\t";
                    }
                    cout << endl;
                    for (int i=1; i < numColumns; i++)
                    {
                        vector<int> data = colVector(activeData.columnNames[i]);
                        double std = stdv(data);
                        cout << fixed << setprecision(4);
                        cout << std << "\t";
                    }
                    cout << endl;
                }
            }
            else if (command == "add")
            {
                string column1, column2;

                if (iss >> column1 >> column2)
                {
                    if (colIndex(column1) != -1 && colIndex(column2) != -1)
                    {
                        vector<int> data1 = colVector(column1);
                        vector<int> data2 = colVector(column2);
                        vector<int> vec = add(data1, data2);
                        cout << column1 << " + " << column2 << endl;
                        for (auto data : vec)
                        {
                            cout << data << endl;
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
                    if (colIndex(column1) != -1 && colIndex(column2) != -1)
                    {
                        vector<int> data1 = colVector(column1);
                        vector<int> data2 = colVector(column2);
                        vector<int> vec = sub(data1, data2);
                        cout << column2 << " - " << column1 << endl;
                        for (auto data : vec)
                        {
                            cout << data << endl;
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
                    if (colIndex(column1) != -1 && colIndex(column2) != -1)
                    {
                        vector<int> data1 = colVector(column1);
                        vector<int> data2 = colVector(column2);
                        double correlation = corr(data1, data2);
                        cout << fixed << setprecision(4);
                        cout << correlation << endl;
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
                    if (colIndex(column1) != -1 && colIndex(column2) != -1)
                    {
                        vector<int> data1 = colVector(column1);
                        vector<int> data2 = colVector(column2);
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
                rows();
            }
            else if (command == "columns")
            {
                columns();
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
                    if (colIndex(columnName) != -1)
                    {
                        vector<int> data = colVector(columnName);
                        vector<int> vec = sortColumn(data);
                        for (auto data : vec)
                        {
                            cout << data << endl;
                        }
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
                        string str = subCommand + " " + subCommand2;
                        man(str);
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
                    if (colIndex(columnName) != -1)
                    {
                        vector<int> vec = colVector(columnName);
                        primes(vec);
                    }
                }
                else
                {
                    cout << "missing parameter" << endl;
                }
            }

            else if (command == "delete")
            {
                string subCommand;
                iss >> subCommand;

                if (subCommand == "occurrence")
                {
                    string columnName;
                    double value;
                    if (iss >> columnName >> value)
                    {
                        if (colIndex(columnName) != -1)
                        {
                            deleteOccurrence(columnName, value);
                        }
                    }
                    else
                    {
                        cout << "missing parameter" << endl;
                    }
                }
                else if (subCommand == "row")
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
                else if (subCommand == "column")
                {
                    string columnName;

                    if (iss >> columnName)
                    {
                        if (colIndex(columnName) != -1)
                        {
                            deleteColumn(columnName);
                        }
                    }
                    else
                    {
                        cout << "missing parameter" << endl;
                    }
                }
                else
                {
                    cout << "Invalid delete command. Please try again"<< endl;
                }
            }
            else if (command == "insert")
            {
                string subCommand;
                iss >> subCommand;

                if (subCommand == "row")
                {
                    vector<double> values;
                    double value;
                    while (iss >> value)
                    {
                        values.push_back(value);
                    }
                    insertRow(values);
                }
                else
                {
                    cout << "Invalid insert command. PLease try again" << endl;
                }
                
            }
            else if (command == "replace")
            {
                string columnName;
                double oldValue, newValue;
                if (iss >> columnName >> oldValue >> newValue)
                {
                    if (colIndex(columnName) != -1)
                    {
                        replaceValue(columnName, oldValue, newValue);
                    }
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
    }
    
    return 0;
}
