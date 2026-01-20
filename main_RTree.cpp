#include "getopt.h"
#include "def_global.h"
#include "indexes/aLIT/containers/relation.h"
#include "indexes/rtree.hpp"

void usage() {
    cerr << endl;
    cerr << "PROJECT" << endl;
    cerr << "       R-tree: Static Temporal Indexing with R*-tree (Boost)" << endl << endl;
    cerr << "USAGE" << endl;
    cerr << "       ./query_RTree.exec [OPTIONS] [DATAFILE] [QUERYFILE]" << endl << endl;
    cerr << "DESCRIPTION" << endl;
    cerr << "       -r runs" << endl;
    cerr << "              set the number of runs per query; by default 1" << endl;
    cerr << "EXAMPLE" << endl;
    cerr << "       ./query_RTree.exe data/books_data_example.txt data/books_queries_example.txt" << endl << endl;
}

int main(int argc, char **argv) {
    Timer tim;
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
    ifstream fData(dataFile);
    if (!fData) {
        cerr << "Error: Cannot open data file: " << dataFile << endl;
        return 1;
    }

    vector<RTreeValue> values;
    while (fData >> first >> second >> third) {
        Point3D point(first, second, third);
        values.emplace_back(make_pair(point, numRecords));
        numRecords++;
    }
    fData.close();
    
    tim.start();
    RTree rtree(values);
    buildTime = tim.stop();

    queryFile = argv[optind + 1];
    ifstream fQuery(queryFile);
    if (!fQuery) {
        cerr << "Error: Cannot open query file: " << queryFile << endl;
        return 1;
    }
    
    while (fQuery >> first >> second >> third >> fourth) {
        numQueries++;
        Box3D query_box(Point3D(0, first, third), Point3D(second, INT_MAX, fourth));
#ifdef WORKLOAD_VECTOR
        vector<RTreeValue> results;
        for (auto r = 0; r < numRuns; r++) {
            results.clear();
            tim.start();
            rtree.query(query_box, results);
            queryTime += tim.stop();
        }
        queryResults += results.size();
#else
        size_t result = 0;
        for (auto r = 0; r < numRuns; r++) {
            result = 0;
            tim.start();
            rtree.query(query_box, result);
            queryTime += tim.stop();
        }
        queryResults += result;
#endif
    }
    fQuery.close();
    
    cout << endl;
    cout << "R-tree" << endl;
    cout << "====================" << endl << endl;
    cout << "Data file            : " << dataFile << endl;
    cout << "Query file           : " << queryFile << endl;
    rtree.print_statistics();
    cout << "Memory usage [MB]    : " << rtree.memory_usage_mb() << endl;
    cout << "Build time [secs]    : " << buildTime << endl;
    cout << "Queries" << endl;
    cout << "Num of queries       : " << numQueries << endl;
    cout << "Num of runs per query: " << numRuns << endl;
    cout << "Query time [secs]    : " << fixed << setprecision(6) << queryTime / numRuns << endl;
    cout << "Total results        : " << queryResults << endl << endl;

    return 0;
}
