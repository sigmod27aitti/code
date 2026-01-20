#ifndef _BUFFER_H_
#define _BUFFER_H_

#include "def_global.h"
#include "../containers/relation.h"
#include <unordered_map>
#include <unordered_set>
#include <map>
#include <list>
#include "../containers/enhanced_HashMap.h"


class Buffer
{
public:
    size_t capacity;

    Buffer();
    Buffer(size_t capacity);
    virtual void insert(RecordId id, Timestamp start) {};
    virtual Timestamp remove(RecordId id) {};
    virtual void insert(Buffer &) {};
    virtual void insert_secAttr(RecordId id, Timestamp start, int secAttr){};
    virtual Timestamp remove_secAttr(RecordId id){};
    virtual Timestamp getMaxStart() {};
    virtual RecordId getMaxRecordId() {};
    virtual size_t getSize() {};
    virtual size_t getMemoryUsage(bool includeSecAttrs = true) { return 0; }
    virtual void print(char c) {};
    virtual void destroy() {};

    // Querying
#ifdef WORKLOAD_VECTOR
    virtual void execute_gOverlaps(RangeQuery Q, vector<RecordId> &result) {};
    virtual void execute_gOverlaps(vector<RecordId> &result) {};

    virtual void executeTimeTravel(RangeQuery Q, int secondAttrLowerConstraint, int secondAttrUpperConstraint, vector<RecordId> &result){ };
    virtual void executeTimeTravel(int secondAttrLowerConstraint, int secondAttrUpperConstraint, vector<RecordId> &result){ };
    
    virtual void executeTimeTravel_greaterthan(RangeQuery Q, int secondAttrLowerConstraint, vector<RecordId> &result){ };
    virtual void executeTimeTravel_greaterthan(int secondAttrLowerConstraint, vector<RecordId> &result){ };
    
    virtual void executeTimeTravel_lowerthan(RangeQuery Q, int secondAttrUpperConstraint, vector<RecordId> &result){ };
    virtual void executeTimeTravel_lowerthan(int secondAttrUpperConstraint, vector<RecordId> &result){ };
#else
    virtual void execute_gOverlaps(RangeQuery Q, size_t &result) {};
    virtual void execute_gOverlaps(size_t &result) {};

    virtual void executeTimeTravel(RangeQuery Q, int secondAttrLowerConstraint, int secondAttrUpperConstraint, size_t &result){ };
    virtual void executeTimeTravel(int secondAttrLowerConstraint, int secondAttrUpperConstraint, size_t &result){ };
    
    virtual void executeTimeTravel_greaterthan(RangeQuery Q, int secondAttrLowerConstraint, size_t &result){ };
    virtual void executeTimeTravel_greaterthan(int secondAttrLowerConstraint, size_t &result){ };
    
    virtual void executeTimeTravel_lowerthan(RangeQuery Q, int secondAttrUpperConstraint, size_t &result){ };
    virtual void executeTimeTravel_lowerthan(int secondAttrUpperConstraint, size_t &result){ };
#endif
};



class Buffer_Map : public Buffer
{
private:
    map<RecordId, Timestamp> entries;

public:
    Buffer_Map();
    Buffer_Map(size_t capacity);
    void insert(RecordId id, Timestamp start);
    void insert(Buffer_Map &);
    void insert_secAttr(RecordId id, Timestamp start, int secAttr){};
    void insert_secAttr(Buffer_Map &){};
    Timestamp remove_secAttr(RecordId id){};
    Timestamp remove(RecordId id);
    size_t getSize();
    void print(char c);

    // Querying
#ifdef WORKLOAD_VECTOR
    void execute_gOverlaps(RangeQuery Q, vector<RecordId> &result);
    void execute_gOverlaps(vector<RecordId> &result);
#else
    void execute_gOverlaps(RangeQuery Q, size_t &result);
    void execute_gOverlaps(size_t &result);
#endif
};



class Buffer_Vector : public Buffer
{
private:
    vector<Timestamp> entries;
    RecordId minRecordId;

public:
    Buffer_Vector();
    Buffer_Vector(size_t capacity);
    void insert(RecordId id, Timestamp start);
    void insert(Buffer_Vector &);
    void insert_secAttr(RecordId id, Timestamp start, int secAttr){};
    void insert_secAttr(Buffer_Vector &){};
    Timestamp remove_secAttr(RecordId id){};
    Timestamp remove(RecordId id);
    size_t getSize();
    void print(char c);

    // Querying
#ifdef WORKLOAD_VECTOR
    void execute_gOverlaps(RangeQuery Q, vector<RecordId> &result);
    void execute_gOverlaps(vector<RecordId> &result);
#else
    void execute_gOverlaps(RangeQuery Q, size_t &result);
    void execute_gOverlaps(size_t &result);
#endif
};



class Buffer_List : public Buffer
{
private:
    list<pair<RecordId, Timestamp> > entries;

public:
    Buffer_List() {};
    Buffer_List(size_t capacity) {};
    void insert(RecordId id, Timestamp start);
//    bool operator< (pair<RecordId, Timestamp> lhs, pair<RecordId, Timestamp> rhs);
    void insert_secAttr(RecordId id, Timestamp start, int secAttr){};
    Timestamp remove_secAttr(RecordId id){};
    Timestamp remove(RecordId id);
    size_t getSize();
    void print(char c);

    // Querying
#ifdef WORKLOAD_VECTOR
    void execute_gOverlaps(RangeQuery Q, vector<RecordId> &result);
    void execute_gOverlaps(vector<RecordId> &result);
#else
    void execute_gOverlaps(RangeQuery Q, size_t &result);
    void execute_gOverlaps(size_t &result);
#endif
};



class Buffer_ICDE16 : public Buffer
{
private:
    UnorderedHashMap<RecordId, pair<RecordId, Timestamp> > *entries;
    UnorderedHashMap<RecordId, pair<RecordId, int> > *secAttrs;
//    UnorderedHashMap<RecordId, pair<RecordId, Timestamp> > entries;

public:
    Buffer_ICDE16();
    Buffer_ICDE16(size_t capacity);
    void insert(RecordId id, Timestamp start);
    void insert_secAttr(RecordId id, Timestamp start, int secAttr);
    void insert(Buffer_ICDE16 &);
    void insert_secAttr(Buffer_ICDE16 &);
    Timestamp remove(RecordId id);
    Timestamp remove_secAttr(RecordId id);
    size_t getSize();
    size_t getMemoryUsage(bool includeSecAttrs = true);
    void print(char c);
    void destroy();
    ~Buffer_ICDE16();

    // Querying
#ifdef WORKLOAD_VECTOR
    void execute_gOverlaps(RangeQuery Q, vector<RecordId> &result);
    void execute_gOverlaps(vector<RecordId> &result);

    void executeTimeTravel(RangeQuery Q, int secondAttrLowerConstraint, int secondAttrUpperConstraint, vector<RecordId> &result);
    void executeTimeTravel(int secondAttrLowerConstraint, int secondAttrUpperConstraint, vector<RecordId> &result);

    void executeTimeTravel_greaterthan(RangeQuery Q, int secondAttrLowerConstraint, vector<RecordId> &result);
    void executeTimeTravel_greaterthan(int secondAttrLowerConstraint, vector<RecordId> &result);
    
    void executeTimeTravel_lowerthan(RangeQuery Q, int secondAttrUpperConstraint, vector<RecordId> &result);
    void executeTimeTravel_lowerthan(int secondAttrUpperConstraint, vector<RecordId> &result);
#else
    void execute_gOverlaps(RangeQuery Q, size_t &result);
    void execute_gOverlaps(size_t &result);

    void executeTimeTravel(RangeQuery Q, int secondAttrLowerConstraint, int secondAttrUpperConstraint, size_t &result);
    void executeTimeTravel(int secondAttrLowerConstraint, int secondAttrUpperConstraint, size_t &result);

    void executeTimeTravel_greaterthan(RangeQuery Q, int secondAttrLowerConstraint, size_t &result);
    void executeTimeTravel_greaterthan(int secondAttrLowerConstraint, size_t &result);
    
    void executeTimeTravel_lowerthan(RangeQuery Q, int secondAttrUpperConstraint, size_t &result);
    void executeTimeTravel_lowerthan(int secondAttrUpperConstraint, size_t &result);
#endif

};
#endif // _BUFFER_H_
