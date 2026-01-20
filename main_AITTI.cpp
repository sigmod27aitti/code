#include "getopt.h"
#include "def_global.h"
#include <iostream>
#include <fstream>
#include <iomanip>
#include "indexes/aLIT/containers/relation.h"
#include "indexes/aitti/aitti.h"

void usage() {
    cerr << endl;
    cerr << "PROJECT" << endl;
    cerr << "       AITTI: Interval Tree with Extended 2chai (unified structure)" << endl << endl;
    cerr << "USAGE" << endl;
    cerr << "       ./query_AITTI.exec [OPTIONS] [DATAFILE] [QUERYFILE]" << endl << endl;
    cerr << "DESCRIPTION" << endl;
    cerr << "       -r runs" << endl;
    cerr << "              set the number of runs per query; by default 1" << endl << endl;
    cerr << "EXAMPLE" << endl;
    cerr << "       ./query_AITTI.exec -r 5 data.txt queries.txt" << endl << endl;
}

int main(int argc, char **argv) {
    Timer tim;
    AITTI* index = nullptr;
    size_t queryResults = 0, numQueries = 0, numRecords = 0;
    double buildTime = 0, queryTime = 0;
    double third, fourth;
    Timestamp first, second;
    char c;
    string dataFile, queryFile;
    size_t numRuns = 1;

    while ((c = getopt(argc, argv, "r:")) != -1) {
        switch (c) {
            case 'r':
                numRuns = atoi(optarg);
                break;
            default:
                cerr << endl << "Error - unknown option '" << c << "'" << endl << endl;
                usage();
                return 1;
        }
    }

    if (argc-optind != 2) {
        usage();
        return 1;
    }

    dataFile = argv[optind];
    queryFile = argv[optind + 1];
       
    ifstream fData(dataFile);
    if (!fData) {
        cerr << "Error: Cannot open data file: " << dataFile << endl;
        return 1;
    }

    Relation data;
    while (fData >> first >> second >> third) {
        data.emplace_back(numRecords, first, second, third);
        numRecords++;
    }
    fData.close();
    
    tim.start();
    sort(data.begin(), data.end());
    index = new AITTI(data, SAMPLE_SIZE);
    buildTime = tim.stop();
    
    ifstream fQuery(queryFile);
    if (!fQuery) {
        cerr << "Error: Cannot open query file: " << queryFile << endl;
        return 1;
    }

    while (fQuery >> first >> second >> third >> fourth) {
        numQueries++;
        vector<RecordId> results;
        for (auto r = 0; r < numRuns; r++) {
            results.clear();
            tim.start();
            index->query(RangeQuery(numQueries, first, second), third, fourth, results);
            queryTime += tim.stop();
        }
        queryResults += results.size();
    }
    fQuery.close();
    
    cout << endl;
    cout << "AITTI" << endl;
    cout << "====================" << endl << endl;
    cout << "Data file            : " << dataFile << endl;
    cout << "Query file           : " << queryFile << endl; 
    cout << "Num of records       : " << numRecords << endl;
    cout << "Build time [secs]    : " << buildTime << endl;
    cout << "Memory usage [MB]    : " << index->get_size_in_mb() << endl << endl;
    
    index->print_statistics();
    
    cout << endl;
    cout << "Queries" << endl;
    cout << "Num of queries       : " << numQueries << endl;
    cout << "Num of runs per query: " << numRuns << endl;
    cout << "Query time [secs]    : " << fixed << setprecision(6) << (queryTime / numRuns) << endl << endl;
    cout << "Total results        : " << queryResults << endl;

    delete index;
      
    return 0;
}
