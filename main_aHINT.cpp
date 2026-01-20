#include "getopt.h"
#include "def_global.h"
#include "indexes/aLIT/containers/relation.h"
#include "indexes/aLIT/indices/hint_m.h"

void usage() {
    cerr << endl;
    cerr << "PROJECT" << endl;
    cerr << "       aHINT: Static Temporal Indexing with Attribute Filtering" << endl << endl;
    cerr << "USAGE" << endl;
    cerr << "       ./query_aHINT.exec [OPTIONS] [DATAFILE] [QUERYFILE]" << endl << endl;
    cerr << "DESCRIPTION" << endl;
    cerr << "       -e" << endl;
    cerr << "              set the leaf partition extent; it is set in seconds" << endl;
    cerr << "       -n" << endl;
    cerr << "              set the number of HINT indices for attribute partitioning" << endl;    
    cerr << "       -r runs" << endl;
    cerr << "              set the number of runs per query; by default 1" << endl;
    cerr << "EXAMPLE" << endl;
    cerr << "       ./query_aHINT.exe -e 86400 -n 8 data/books_data_example.txt data/books_queries_example.txt" << endl << endl;
}

int main(int argc, char **argv) {
    Timer tim;
    vector<HINT_M_Dynamic_Second_Attr*> indexes;
    size_t totalResult = 0, numQueries = 0, numRecords = 0;
    int indexStart = 0, indexEnd = 0, numberOfIndices;
    double buildTime = 0, queryTime = 0;
    double third, fourth;
    Timestamp first, second, leafPartitionExtent = 0;
    RecordId recordId;
    char c;
    string dataFile, queryFile;
    size_t numRuns = 1;

    while ((c = getopt(argc, argv, "e:n:r:")) != -1) {
        switch (c) {
            case 'e':
                leafPartitionExtent = atoi(optarg);
                break;
           case 'n':
                numberOfIndices = atoi(optarg);
               break;
            case 'r':
                numRuns = atoi(optarg);
                break;
            default:
                cerr << endl << "Error - unknown option '" << c << "'" << endl << endl;
                usage();
                return 1;
        }
    }

    if (argc-optind != 2 || leafPartitionExtent <= 0) {
        usage();
        return 1;
    }

    size_t segment = ((MAX_ATTRIBUTE_VALUE + numberOfIndices) / numberOfIndices);

    dataFile = argv[optind];
    queryFile = argv[optind + 1];
    
    indexes.resize(numberOfIndices);    
    for(int i = 0; i < numberOfIndices; i++)
        indexes[i] = new HINT_M_Dynamic_Second_Attr(leafPartitionExtent);

    ifstream fData(dataFile);
    if (!fData) {
        cerr << "Error: Cannot open data file: " << dataFile << endl;
        return 1;
    }

    tim.start();
    while (fData >> first >> second >> third) {
        indexStart = third / segment;
        indexes[indexStart]->insert(Record(numRecords, first, second, third));
        numRecords++;
    }
    buildTime = tim.stop();
    fData.close();
    
    size_t totalMemory = 0;
    for(int i = 0; i < numberOfIndices; i++)
        totalMemory += indexes[i]->getMemoryUsage();
    
    ifstream fQuery(queryFile);
    if (!fQuery) {
        cerr << "Error: Cannot open query file: " << queryFile << endl;
        return 1;
    }

    while (fQuery >> first >> second >> third >> fourth) {
        numQueries++;
        indexStart = third / segment;
        indexEnd = fourth / segment;
#ifdef WORKLOAD_VECTOR
        vector<RecordId> results;
        for (auto r = 0; r < numRuns; r++) {
            results.clear();
            if (indexStart != indexEnd) {
                tim.start();
                indexes[indexStart]->executeTimeTravel_greaterthan(RangeQuery(numQueries, first, second), third - 1, results);
                queryTime += tim.stop();

                for (int i = indexStart + 1; i < indexEnd; i++) {
                    tim.start();
                    indexes[i]->execute_pureTimeTravel(RangeQuery(numQueries, first, second), results);
                    queryTime += tim.stop();
                }

                tim.start();
                indexes[indexEnd]->executeTimeTravel_lowerthan(RangeQuery(numQueries, first, second), fourth + 1, results);
                queryTime += tim.stop();
            }
            else {
                tim.start();
                indexes[indexStart]->execute_rangeTimeTravel(RangeQuery(numQueries, first, second), third - 1, fourth + 1, results);
                queryTime += tim.stop();
            }
        }
        totalResult += results.size();
#else
        size_t result = 0;
        for (auto r = 0; r < numRuns; r++) {
            result = 0;
            if (indexStart != indexEnd) {
                tim.start();
                result = indexes[indexStart]->executeTimeTravel_greaterthan(RangeQuery(numQueries, first, second), third - 1);
                queryTime += tim.stop();

                for (int i = indexStart + 1; i < indexEnd; i++) {
                    tim.start();
                    result ^= indexes[i]->execute_pureTimeTravel(RangeQuery(numQueries, first, second));
                    queryTime += tim.stop();
                }

                tim.start();
                result ^= indexes[indexEnd]->executeTimeTravel_lowerthan(RangeQuery(numQueries, first, second), fourth + 1);
                queryTime += tim.stop();
            }
            else {
                tim.start();
                result = indexes[indexStart]->execute_rangeTimeTravel(RangeQuery(numQueries, first, second), third - 1, fourth + 1);
                queryTime += tim.stop();
            }
        }
        totalResult += result;
#endif
    }
    fQuery.close();
    
    cout << endl;
    cout << "aHINT" << endl;
    cout << "====================" << endl << endl;
    cout << "Data file                  : " << dataFile << endl;
    cout << "Query file                 : " << queryFile << endl;
    cout << "Num of records             : " << numRecords << endl;
    cout << "Num of attribute partitions: " << numberOfIndices << endl;
    cout << "Build time [secs]          : " << buildTime << endl;
    cout << "Memory usage [MB]          : " << totalMemory / (1024.0 * 1024.0) << endl;
    cout << "Queries" << endl;
    cout << "Num of queries             : " << numQueries << endl;
    cout << "Num of runs per query      : " << numRuns << endl;
    cout << "Total result [COUNT]       : " << totalResult << endl;
    cout << "Query time [secs]          : " << fixed << setprecision(6) << queryTime / numRuns << endl << endl;

    for(int i = 0; i < numberOfIndices; i++)
        delete indexes[i];
      
    return 0;
}
