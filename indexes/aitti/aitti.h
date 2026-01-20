#ifndef AITTI_H
#define AITTI_H

#include "indexes/aLIT/containers/relation.h"
#include "rish.hpp"
#include <stack>
#include <climits>

#define VECTORIZATION_THRESHOLD 1024

struct AITTIStats {
    int height;
    int total_nodes;
    int internal_nodes;
    int leaf_nodes;
    int rish_nodes;
    int vector_nodes;
    int empty_nodes;
    size_t total_records;
    size_t min_node_size;
    size_t max_node_size;
    double avg_node_size;
    double rish_memory_mb;
    double vector_memory_mb;
    double node_overhead_mb;
    double total_memory_mb;
};

class AITTINode {
    public:
        RelationAttr bA;
        int minAttr;
        int maxAttr;
        Timestamp center;
        AITTINode *left, *right;
        
        union {
            Rish* rish;
            struct {
                vector<Timestamp>* starts;
                vector<Timestamp>* ends;
            };
        };
        
        bool usesRish = false;
        unsigned int level;
        
        AITTINode();
        AITTINode(Timestamp center, unsigned int level);
        AITTINode(const unsigned int level, vector<RecordPlus>::const_iterator iterBegin, vector<RecordPlus>::const_iterator iterEnd);
        AITTINode(const unsigned int level, RelationIterator iterBegin, RelationIterator iterEnd, unsigned int sample_size);
        ~AITTINode();
        
        void insert(const Record &r);
        void remove(const Record &r);
        size_t size() const;
};

class AITTI {
    public:
        AITTINode *root;
        Timestamp D_aitti;

        AITTI(const vector<RecordPlus> &R);
        AITTI(const Relation &R, unsigned int sample_size);
        AITTI();
        ~AITTI();
        
        void update_domain(Timestamp D);
        void build(const Relation &R);
        void insert(const Record &r);
        void insert_hybrid(const Record &r);
        void query(RangeQuery Q, int lowerConstraint, int upperConstraint, vector<RecordId>& results);
        float get_size_in_mb();
        int get_height();
        AITTIStats get_statistics();
        void print_statistics();
        void remove(const Record &r);
};

#endif
