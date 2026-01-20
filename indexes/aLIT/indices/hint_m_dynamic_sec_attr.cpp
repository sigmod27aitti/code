#include "hint_m.h"

inline void HINT_M_Subs_CM::updateCounters(const Record &r) {
    int level = 0;
    Timestamp a = r.start >> (this->maxBits-this->numBits);
    Timestamp b = r.end   >> (this->maxBits-this->numBits);
    Timestamp prevb;
    int firstfound = 0, lastfound = 0;
    
    
    while (level < this->height && a <= b)
    {
        if (a%2)
        { //last bit of a is 1
            if (firstfound)
            {
                if ((a == b) && (!lastfound))
                {
                    this->pRepsIn_sizes[level][a]++;
                    lastfound = 1;
                }
                else
                    this->pRepsAft_sizes[level][a]++;
            }
            else
            {
                if ((a == b) && (!lastfound))
                    this->pOrgsIn_sizes[level][a]++;
                else
                    this->pOrgsAft_sizes[level][a]++;
                firstfound = 1;
            }
            a++;
        }
        if (!(b%2))
        { //last bit of b is 0
            prevb = b;
            b--;
            if ((!firstfound) && b < a)
            {
                if (!lastfound)
                    this->pOrgsIn_sizes[level][prevb]++;
                else
                    this->pOrgsAft_sizes[level][prevb]++;
            }
            else
            {
                if (!lastfound)
                {
                    this->pRepsIn_sizes[level][prevb]++;
                    lastfound = 1;
                }
                else
                {
                    this->pRepsAft_sizes[level][prevb]++;
                }
            }
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
        level++;
    }
}


// Assumes that partitions to be updated already exist
inline void HINT_M_Dynamic_Second_Attr::updatePartitions(const Record &r) {
    int level = 0;
    Timestamp a = r.start >> (this->maxBits-this->numBits);
    Timestamp b = r.end   >> (this->maxBits-this->numBits);
    Timestamp prevb;
    int firstfound = 0, lastfound = 0;
    
    while (level < this->height && a <= b) {
        if (a%2)
        { //last bit of a is 1
            if (firstfound) {
                if ((a == b) && (!lastfound)) {
                    this->pRepsInIds[level][a].emplace_back(r.id);
                    this->pRepsInTimestamps[level][a].emplace_back(r.start, r.end);
                    this->pRepsInAttrs[level][a].emplace_back(r.secondAttr);
                    lastfound = 1;
                }
                else {
                    this->pRepsAftIds[level][a].emplace_back(r.id);
                    this->pRepsAftTimestamps[level][a].emplace_back(r.start, r.end);
                    this->pRepsAftAttrs[level][a].emplace_back(r.secondAttr);
                }
            }
            else {
                if ((a == b) && (!lastfound)) {
                    this->pOrgsInIds[level][a].emplace_back(r.id);
                    this->pOrgsInTimestamps[level][a].emplace_back(r.start, r.end);
                    this->pOrgsInAttrs[level][a].emplace_back(r.secondAttr);
                }
                else {
                    this->pOrgsAftIds[level][a].emplace_back(r.id);
                    this->pOrgsAftTimestamps[level][a].emplace_back(r.start, r.end);
                    this->pOrgsAftAttrs[level][a].emplace_back(r.secondAttr);
                }
                firstfound = 1;
            }
            a++;
        }
        if (!(b%2))
        { //last bit of b is 0
            prevb = b;
            b--;
            if ((!firstfound) && b < a) {
                if (!lastfound) {
                    this->pOrgsInIds[level][prevb].emplace_back(r.id);
                    this->pOrgsInTimestamps[level][prevb].emplace_back(r.start, r.end);
                    this->pOrgsInAttrs[level][prevb].emplace_back(r.secondAttr);
                }
                else {
                    this->pOrgsAftIds[level][prevb].emplace_back(r.id);
                    this->pOrgsAftTimestamps[level][prevb].emplace_back(r.start, r.end);
                    this->pOrgsAftAttrs[level][prevb].emplace_back(r.secondAttr);
                }
            }
            else {
                if (!lastfound) {
                    this->pRepsInIds[level][prevb].emplace_back(r.id);
                    this->pRepsInTimestamps[level][prevb].emplace_back(r.start, r.end);
                    this->pRepsInAttrs[level][prevb].emplace_back(r.secondAttr);
                    lastfound = 1;
                }
                else {
                    this->pRepsAftIds[level][prevb].emplace_back(r.id);
                    this->pRepsAftTimestamps[level][prevb].emplace_back(r.start, r.end);
                    this->pRepsAftAttrs[level][prevb].emplace_back(r.secondAttr);
                }
            }
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
        level++;
    }
}


// Creates a HINT^m containing one empty partition, no hierarchy
HINT_M_Dynamic_Second_Attr::HINT_M_Dynamic_Second_Attr(Timestamp leafPartitionExtent) {
    this->leafPartitionExtent = leafPartitionExtent;
    this->gstart = 0;
    this->gend   = this->leafPartitionExtent;
    this->maxBits = int(log2(this->gend-this->gstart)+1);
    
    // Size for RecordId, vector<pair<Timestamp, Timestamp > > unset.
    this->pOrgsInIds.resize(this->height);
    this->pOrgsInIds[0].resize(1);
    this->pOrgsInTimestamps.resize(this->height);
    this->pOrgsInTimestamps[0].resize(1);
    this->pOrgsInAttrs.resize(this->height);
    this->pOrgsInAttrs[0].resize(1);

    this->pOrgsAftIds.resize(this->height);
    this->pOrgsAftIds[0].resize(1);
    this->pOrgsAftTimestamps.resize(this->height);
    this->pOrgsAftTimestamps[0].resize(1);
    this->pOrgsAftAttrs.resize(this->height);
    this->pOrgsAftAttrs[0].resize(1);

    this->pRepsInIds.resize(this->height);
    this->pRepsInIds[0].resize(1);
    this->pRepsInTimestamps.resize(this->height);
    this->pRepsInTimestamps[0].resize(1);
    this->pRepsInAttrs.resize(this->height);
    this->pRepsInAttrs[0].resize(1);

    this->pRepsAftIds.resize(this->height);
    this->pRepsAftIds[0].resize(1);
    this->pRepsAftTimestamps.resize(this->height);
    this->pRepsAftTimestamps[0].resize(1);
    this->pRepsAftAttrs.resize(this->height);
    this->pRepsAftAttrs[0].resize(1);
}


// Creates a HINT+m for input R.
HINT_M_Dynamic_Second_Attr::HINT_M_Dynamic_Second_Attr(const Relation &R, const unsigned int numBits, const unsigned int maxBits) : HierarchicalIndex(R, numBits, maxBits) {
    this->gstart = R.gstart;
    this->gend = R.gend;
    this->leafPartitionExtent = ceil((R.gend-R.gstart)/(float)pow(2, this->numBits));
    

    // Step 1: one pass to count the contents inside each partition.
    this->pOrgsIn_sizes  = (RecordId **)malloc(this->height*sizeof(RecordId *));
    this->pOrgsAft_sizes = (RecordId **)malloc(this->height*sizeof(RecordId *));
    this->pRepsIn_sizes  = (size_t **)malloc(this->height*sizeof(size_t *));
    this->pRepsAft_sizes = (size_t **)malloc(this->height*sizeof(size_t *));
    
    for (auto l = 0; l < this->height; l++)
    {
        auto cnt = (int)(pow(2, this->numBits-l));
        
        //calloc allocates memory and sets each counter to 0
        this->pOrgsIn_sizes[l]  = (RecordId *)calloc(cnt, sizeof(RecordId));
        this->pOrgsAft_sizes[l] = (RecordId *)calloc(cnt, sizeof(RecordId));
        this->pRepsIn_sizes[l]  = (size_t *)calloc(cnt, sizeof(size_t));
        this->pRepsAft_sizes[l] = (size_t *)calloc(cnt, sizeof(size_t));
    }
    
    for (const Record &r : R)
        this->updateCounters(r);
    
    // Step 2: allocate necessary memory.
    this->pOrgsInIds.resize(this->height);
    this->pOrgsAftIds.resize(this->height);
    this->pRepsInIds.resize(this->height);
    this->pRepsAftIds.resize(this->height);
    this->pOrgsInTimestamps.resize(this->height);
    this->pOrgsAftTimestamps.resize(this->height);
    this->pRepsInTimestamps.resize(this->height);
    this->pRepsAftTimestamps.resize(this->height);

    this->pOrgsInAttrs.resize(this->height);
    this->pOrgsAftAttrs.resize(this->height);
    this->pRepsInAttrs.resize(this->height);
    this->pRepsAftAttrs.resize(this->height);
    for (auto l = 0; l < this->height; l++)
    {
        auto cnt = (int)(pow(2, this->numBits-l));
        
        this->pOrgsInIds[l].resize(cnt);
        this->pOrgsAftIds[l].resize(cnt);
        this->pRepsInIds[l].resize(cnt);
        this->pRepsAftIds[l].resize(cnt);
        this->pOrgsInTimestamps[l].resize(cnt);
        this->pOrgsAftTimestamps[l].resize(cnt);
        this->pRepsInTimestamps[l].resize(cnt);
        this->pRepsAftTimestamps[l].resize(cnt);

        this->pOrgsInAttrs[l].resize(cnt);
        this->pOrgsAftAttrs[l].resize(cnt);
        this->pRepsInAttrs[l].resize(cnt);
        this->pRepsAftAttrs[l].resize(cnt);
        for (auto pId = 0; pId < cnt; pId++)
        {
            this->pOrgsInIds[l][pId].reserve(this->pOrgsIn_sizes[l][pId]);
            this->pOrgsAftIds[l][pId].reserve(this->pOrgsAft_sizes[l][pId]);
            this->pRepsInIds[l][pId].reserve(this->pRepsIn_sizes[l][pId]);
            this->pRepsAftIds[l][pId].reserve(this->pRepsAft_sizes[l][pId]);
            this->pOrgsInTimestamps[l][pId].reserve(this->pOrgsIn_sizes[l][pId]);
            this->pOrgsAftTimestamps[l][pId].reserve(this->pOrgsAft_sizes[l][pId]);
            this->pRepsInTimestamps[l][pId].reserve(this->pRepsIn_sizes[l][pId]);
            this->pRepsAftTimestamps[l][pId].reserve(this->pRepsAft_sizes[l][pId]);

            this->pOrgsInAttrs[l][pId].reserve(this->pOrgsIn_sizes[l][pId]);
            this->pOrgsAftAttrs[l][pId].reserve(this->pOrgsAft_sizes[l][pId]);
            this->pRepsInAttrs[l][pId].reserve(this->pRepsIn_sizes[l][pId]);
            this->pRepsAftAttrs[l][pId].reserve(this->pRepsAft_sizes[l][pId]);
        }
    }
    
    // Step 3: fill partitions.
    for (const Record &r : R)
        this->updatePartitions(r);
    
    // Free auxiliary memory.
    for (auto l = 0; l < this->height; l++)
    {
        free(this->pOrgsIn_sizes[l]);
        free(this->pOrgsAft_sizes[l]);
        free(this->pRepsIn_sizes[l]);
        free(this->pRepsAft_sizes[l]);
    }
    free(this->pOrgsIn_sizes);
    free(this->pOrgsAft_sizes);
    free(this->pRepsIn_sizes);
    free(this->pRepsAft_sizes);
}


void HINT_M_Dynamic_Second_Attr::getStats() {
    size_t sum = 0;


    this->numPartitions = this->numEmptyPartitions = 0;
    for (auto l = 0; l < this->height; l++)
    {
        auto cnt = pow(2, this->numBits-l);
        
        this->numPartitions += cnt;
        for (int pid = 0; pid < cnt; pid++)
        {
            this->numOriginalsIn  += this->pOrgsInIds[l][pid].size();
            this->numOriginalsAft += this->pOrgsAftIds[l][pid].size();
            this->numReplicasIn   += this->pRepsInIds[l][pid].size();
            this->numReplicasAft  += this->pRepsAftIds[l][pid].size();
            if ((this->pOrgsInIds[l][pid].empty()) && (this->pOrgsAftIds[l][pid].empty()) && (this->pRepsInIds[l][pid].empty()) && (this->pRepsAftIds[l][pid].empty()))
                this->numEmptyPartitions++;
        }
    }
    
    this->avgPartitionSize = (float)(this->numIndexedRecords+this->numReplicasIn+this->numReplicasAft)/(this->numPartitions-numEmptyPartitions);
}


void HINT_M_Dynamic_Second_Attr::print(char c) {
    for (auto l = 0; l < this->height; l++)
    {
        auto cnt = pow(2, this->numBits-l);
        
        cout << "Level " << l << " contaning " << cnt << " partition(s)" << endl;
        for (auto p = 0; p < cnt; p++)
        {
            cout << "\tPartition " << p << endl;
            cout << "\t\tOrgsIn[" << p << "] (" << this->pOrgsInIds[l][p].size() << "):";
            for (auto i = 0; i < this->pOrgsInIds[l][p].size(); i++)
            {
                cout << " " << c << this->pOrgsInIds[l][p][i] << "[" << this->pOrgsInTimestamps[l][p][i].first << ".." << this->pOrgsInTimestamps[l][p][i].second << "]";
            }
            cout << endl;
            cout << "\t\tOrgsAft[" << p << "] (" << this->pOrgsAftIds[l][p].size() << "):";
            for (auto i = 0; i < this->pOrgsAftIds[l][p].size(); i++)
            {
                cout << " " << c << this->pOrgsAftIds[l][p][i] << "[" << this->pOrgsAftTimestamps[l][p][i].first << ".." << this->pOrgsAftTimestamps[l][p][i].second << "]";
            }
            cout << endl;
            cout << "\t\tRepsIn[" << p << "] (" << this->pRepsInIds[l][p].size() << "):";
            for (auto i = 0; i < this->pRepsInIds[l][p].size(); i++)
            {
                cout << " " << c << this->pRepsInIds[l][p][i] << "[" << this->pRepsInTimestamps[l][p][i].first << ".." << this->pRepsInTimestamps[l][p][i].second << "]";
            }
            cout << endl;
            cout << "\t\tRepsAft[" << p << "] (" << this->pRepsAftIds[l][p].size() << "):";
            for (auto i = 0; i < this->pRepsAftIds[l][p].size(); i++)
            {
                cout << " " << c << this->pRepsAftIds[l][p][i] << "[" << this->pRepsAftTimestamps[l][p][i].first << ".." << this->pRepsAftTimestamps[l][p][i].second << "]";
            }
            cout << endl;
        }
    }
}

size_t HINT_M_Dynamic_Second_Attr::getMemoryUsage() {
    size_t size = sizeof(*this);

    for (auto l = 0; l < this->height; l++) {
        auto numPartitions = pow(2, this->numBits-l);

        for (auto i = 0; i < numPartitions; i++) {
            size += this->pOrgsInIds[l][i].capacity() * sizeof(RecordId);
            size += this->pOrgsAftIds[l][i].capacity() * sizeof(RecordId);
            size += this->pRepsInIds[l][i].capacity() * sizeof(RecordId);
            size += this->pRepsAftIds[l][i].capacity() * sizeof(RecordId);

            size += this->pOrgsInTimestamps[l][i].capacity() * sizeof(pair<Timestamp, Timestamp>);
            size += this->pOrgsAftTimestamps[l][i].capacity() * sizeof(pair<Timestamp, Timestamp>);
            size += this->pRepsInTimestamps[l][i].capacity() * sizeof(pair<Timestamp, Timestamp>);
            size += this->pRepsAftTimestamps[l][i].capacity() * sizeof(pair<Timestamp, Timestamp>);

            size += this->pOrgsInAttrs[l][i].capacity() * sizeof(int);
            size += this->pOrgsAftAttrs[l][i].capacity() * sizeof(int);
            size += this->pRepsInAttrs[l][i].capacity() * sizeof(int);
            size += this->pRepsAftAttrs[l][i].capacity() * sizeof(int);
        }

        size += numPartitions * sizeof(vector<RecordId>);
        size += numPartitions * sizeof(vector<RecordId>);
        size += numPartitions * sizeof(vector<RecordId>);
        size += numPartitions * sizeof(vector<RecordId>);

        size += numPartitions * sizeof(vector<pair<Timestamp, Timestamp>>);
        size += numPartitions * sizeof(vector<pair<Timestamp, Timestamp>>);
        size += numPartitions * sizeof(vector<pair<Timestamp, Timestamp>>);
        size += numPartitions * sizeof(vector<pair<Timestamp, Timestamp>>);

        size += numPartitions * sizeof(vector<int>);
        size += numPartitions * sizeof(vector<int>);
        size += numPartitions * sizeof(vector<int>);
        size += numPartitions * sizeof(vector<int>);
    }

    return size;
}


// Querying
#ifdef WORKLOAD_VECTOR
void HINT_M_Dynamic_Second_Attr::execute_pureTimeTravel(RangeQuery Q, vector<RecordId> &result) {
    vector<pair<Timestamp, Timestamp> >::iterator iter, iterStart, iterEnd;
    RelationIdIterator iterI, iterIStart, iterIEnd;
    Timestamp a = Q.start >> (this->maxBits-this->numBits); // prefix
    Timestamp b = Q.end   >> (this->maxBits-this->numBits); // prefix
    bool foundzero = false;
    bool foundone = false;
    

    for (auto l = 0; l < this->numBits; l++)
    {
        if (foundone && foundzero)
        {
            // Partition totally covers lowest-level partition range that includes query range
            // all contents are guaranteed to be results
            
            // Handle the partition that contains a: consider both originals and replicas
            iterIStart = this->pRepsInIds[l][a].begin();
            iterIEnd = this->pRepsInIds[l][a].end();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                result.push_back(*iterI);
            }
            iterIStart =this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                result.push_back(*iterI);
            }
            
            // Handle rest: consider only originals
            for (auto j = a; j <= b; j++)
            {
                iterIStart = this->pOrgsInIds[l][j].begin();
                iterIEnd = this->pOrgsInIds[l][j].end();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    result.push_back(*iterI);
                }
                iterIStart = this->pOrgsAftIds[l][j].begin();
                iterIEnd = this->pOrgsAftIds[l][j].end();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    result.push_back(*iterI);
                }
            }
        }
        else
        {
            // Comparisons needed
            
            // Handle the partition that contains a: consider both originals and replicas, comparisons needed
            if (a == b)
            {
                // Special case when query overlaps only one partition, Lemma 3
                if (!foundzero && !foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if ((iter->first <= Q.end) && (Q.start <= iter->second))
                        {
                            result.push_back(*iterI);
                        }
                        iterI++;
                    }
                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            result.push_back(*iterI);
                        }
                        iterI++;
                    }
                }
                else if (foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            result.push_back(*iterI);
                        }
                        iterI++;
                    }
                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            result.push_back(*iterI);
                        }
                        iterI++;
                    }
                }
                else if (foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            result.push_back(*iterI);
                        }
                        iterI++;
                    }
                    iterIStart = this->pOrgsAftIds[l][a].begin();
                    iterIEnd = this->pOrgsAftIds[l][a].end();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        result.push_back(*iterI);
                    }
                }
            }
            else
            {
                // Lemma 1
                if (!foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            result.push_back(*iterI);
                        }
                        iterI++;
                    }
                }
                else
                {
                    iterIStart = this->pOrgsInIds[l][a].begin();
                    iterIEnd = this->pOrgsInIds[l][a].end();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        result.push_back(*iterI);
                    }
                }
                iterI = this->pOrgsAftIds[l][a].begin();
                iterStart = this->pOrgsAftTimestamps[l][a].begin();
                iterEnd = this->pOrgsAftTimestamps[l][a].end();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    result.push_back(*iterI);
                    iterI++;
                }
            }

            // Lemma 1, 3
            if (!foundzero)
            {
                iterI = this->pRepsInIds[l][a].begin();
                iterStart = this->pRepsInTimestamps[l][a].begin();
                iterEnd = this->pRepsInTimestamps[l][a].end();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if (Q.start <= iter->second)
                    {
                        result.push_back(*iterI);
                    }
                    iterI++;
                }
            }
            else
            {
                iterIStart = this->pRepsInIds[l][a].begin();
                iterIEnd = this->pRepsInIds[l][a].end();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    result.push_back(*iterI);
                }
            }

            iterIStart = this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                result.push_back(*iterI);
            }

            if (a < b)
            {
                if (!foundone)
                {
                    // Handle the rest before the partition that contains b: consider only originals, no comparisons needed
                    for (auto j = a+1; j < b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            result.push_back(*iterI);
                        }
                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            result.push_back(*iterI);
                        }
                    }

                    // Handle the partition that contains b: consider only originals, comparisons needed
                    iterI = this->pOrgsInIds[l][b].begin();
                    iterStart = this->pOrgsInTimestamps[l][b].begin();
                    iterEnd = this->pOrgsInTimestamps[l][b].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            result.push_back(*iterI);
                        }
                        iterI++;
                    }
                    iterI = this->pOrgsAftIds[l][b].begin();
                    iterStart = this->pOrgsAftTimestamps[l][b].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][b].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            result.push_back(*iterI);
                        }
                        iterI++;
                    }
                }
                else
                {
                    for (auto j = a+1; j <= b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            result.push_back(*iterI);
                        }
                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            result.push_back(*iterI);
                        }
                    }
                }
            }
            
            if ((!foundone) && (b%2)) //last bit of b is 1
                foundone = 1;
            if ((!foundzero) && (!(a%2))) //last bit of a is 0
                foundzero = 1;
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
    }
    
    // Handle root.
    if (foundone && foundzero)
    {
        // All contents are guaranteed to be results
        iterIStart = this->pOrgsInIds[this->numBits][0].begin();
        iterIEnd = this->pOrgsInIds[this->numBits][0].end();
        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
        {
            result.push_back(*iterI);
        }
    }
    else
    {
        // Comparisons needed
        iterI = this->pOrgsInIds[this->numBits][0].begin();
        iterStart = this->pOrgsInTimestamps[this->numBits][0].begin();
        iterEnd = this->pOrgsInTimestamps[this->numBits][0].end();
        for (iter = iterStart; iter != iterEnd; iter++)
        {
            if ((iter->first <= Q.end) && (Q.start <= iter->second))
            {
                result.push_back(*iterI);
            }
            iterI++;
        }
    }
}

void HINT_M_Dynamic_Second_Attr::execute_rangeTimeTravel(RangeQuery Q, int secondAttrLowerConstraint, int secondAttrUpperConstraint, vector<RecordId> &result) {
    vector<pair<Timestamp, Timestamp> >::iterator iter, iterStart, iterEnd;
    RelationIdIterator iterI, iterIStart, iterIEnd;
    vector<int>::iterator iterA;
    Timestamp a = Q.start >> (this->maxBits-this->numBits); // prefix
    Timestamp b = Q.end   >> (this->maxBits-this->numBits); // prefix
    bool foundzero = false;
    bool foundone = false;
    

    for (auto l = 0; l < this->numBits; l++)
    {
        if (foundone && foundzero)
        {
            // Partition totally covers lowest-level partition range that includes query range
            // all contents are guaranteed to be results
            
            // Handle the partition that contains a: consider both originals and replicas
            iterIStart = this->pRepsInIds[l][a].begin();
            iterIEnd = this->pRepsInIds[l][a].end();
            iterA = this->pRepsInAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                    result.push_back(*iterI);
                }
                iterA++;
            }
            iterIStart =this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();
            iterA = this->pRepsAftAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                    result.push_back(*iterI);
                }
                iterA++;
            }
            
            // Handle rest: consider only originals
            for (auto j = a; j <= b; j++)
            {
                iterIStart = this->pOrgsInIds[l][j].begin();
                iterIEnd = this->pOrgsInIds[l][j].end();
                iterA = this->pOrgsInAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                        result.push_back(*iterI);
                    }
                    iterA++;
                }

                iterIStart = this->pOrgsAftIds[l][j].begin();
                iterIEnd = this->pOrgsAftIds[l][j].end();
                iterA = this->pOrgsAftAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                        result.push_back(*iterI);
                    }
                    iterA++;
                }
            }
        }
        else
        {
            // Comparisons needed
            
            // Handle the partition that contains a: consider both originals and replicas, comparisons needed
            if (a == b)
            {
                // Special case when query overlaps only one partition, Lemma 3
                if (!foundzero && !foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if ((iter->first <= Q.end) && (Q.start <= iter->second))
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();
                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();
                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterIStart = this->pOrgsAftIds[l][a].begin();
                    iterIEnd = this->pOrgsAftIds[l][a].end();
                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                            result.push_back(*iterI);
                        }
                        iterA++;
                    }
                }
            }
            else
            {
                // Lemma 1
                if (!foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else
                {
                    iterIStart = this->pOrgsInIds[l][a].begin();
                    iterIEnd = this->pOrgsInIds[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                            result.push_back(*iterI);
                        }
                        iterA++;
                    }
                }
                iterI = this->pOrgsAftIds[l][a].begin();
                iterStart = this->pOrgsAftTimestamps[l][a].begin();
                iterEnd = this->pOrgsAftTimestamps[l][a].end();
                iterA = this->pOrgsAftAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                        result.push_back(*iterI);
                    }
                    iterI++;
                    iterA++;
                }
            }

            // Lemma 1, 3
            if (!foundzero)
            {
                iterI = this->pRepsInIds[l][a].begin();
                iterStart = this->pRepsInTimestamps[l][a].begin();
                iterEnd = this->pRepsInTimestamps[l][a].end();
                iterA = this->pRepsInAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if (Q.start <= iter->second)
                    {
                        if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                            result.push_back(*iterI);
                        }
                    }
                    iterI++;
                    iterA++;
                }
            }
            else
            {
                iterIStart = this->pRepsInIds[l][a].begin();
                iterIEnd = this->pRepsInIds[l][a].end();
                iterA = this->pRepsInAttrs[l][a].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                        result.push_back(*iterI);
                    }
                    iterA++;
                }
            }

            iterIStart = this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();
            iterA = this->pRepsAftAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                    result.push_back(*iterI);
                }
                iterA++;
            }

            if (a < b)
            {
                if (!foundone)
                {
                    // Handle the rest before the partition that contains b: consider only originals, no comparisons needed
                    for (auto j = a+1; j < b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();
                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }
                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();
                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }
                    }

                    // Handle the partition that contains b: consider only originals, comparisons needed
                    iterI = this->pOrgsInIds[l][b].begin();
                    iterStart = this->pOrgsInTimestamps[l][b].begin();
                    iterEnd = this->pOrgsInTimestamps[l][b].end();
                    iterA = this->pOrgsInAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                    iterI = this->pOrgsAftIds[l][b].begin();
                    iterStart = this->pOrgsAftTimestamps[l][b].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][b].end();
                    iterA = this->pOrgsAftAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else
                {
                    for (auto j = a+1; j <= b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();
                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }
                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();
                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }
                    }
                }
            }
            
            if ((!foundone) && (b%2)) //last bit of b is 1
                foundone = 1;
            if ((!foundzero) && (!(a%2))) //last bit of a is 0
                foundzero = 1;
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
    }
    
    // Handle root.
    if (foundone && foundzero)
    {
        // All contents are guaranteed to be results
        iterIStart = this->pOrgsInIds[this->numBits][0].begin();
        iterIEnd = this->pOrgsInIds[this->numBits][0].end();
        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
        {
            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                result.push_back(*iterI);
            }
            iterA++;
        }
    }
    else
    {
        // Comparisons needed
        iterI = this->pOrgsInIds[this->numBits][0].begin();
        iterStart = this->pOrgsInTimestamps[this->numBits][0].begin();
        iterEnd = this->pOrgsInTimestamps[this->numBits][0].end();
        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iter = iterStart; iter != iterEnd; iter++)
        {
            if ((iter->first <= Q.end) && (Q.start <= iter->second))
            {
                if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                    result.push_back(*iterI);
                }
            }
            iterI++;
            iterA++;
        }
    }
}

void HINT_M_Dynamic_Second_Attr::executeTimeTravel_greaterthan(RangeQuery Q, int secondAttrLowerConstraint, vector<RecordId> &result) {
    vector<pair<Timestamp, Timestamp> >::iterator iter, iterStart, iterEnd;
    RelationIdIterator iterI, iterIStart, iterIEnd;
    vector<int>::iterator iterA, iterAStart, iterAEnd;
    Timestamp a = Q.start >> (this->maxBits-this->numBits); // prefix
    Timestamp b = Q.end   >> (this->maxBits-this->numBits); // prefix
    bool foundzero = false;
    bool foundone = false;
    

    for (auto l = 0; l < this->numBits; l++)
    {
        if (foundone && foundzero)
        {
            // Partition totally covers lowest-level partition range that includes query range
            // all contents are guaranteed to be results
            
            // Handle the partition that contains a: consider both originals and replicas
            iterIStart = this->pRepsInIds[l][a].begin();
            iterIEnd = this->pRepsInIds[l][a].end();

            iterA= this->pRepsInAttrs[l][a].begin();

            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint){
                    result.push_back(*iterI);
                }
                iterA++;
            }

            iterIStart =this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();

            iterA= this->pRepsAftAttrs[l][a].begin();

            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint){
                    result.push_back(*iterI);
                }
                iterA++;
            }
            
            // Handle rest: consider only originals
            for (auto j = a; j <= b; j++)
            {
                iterIStart = this->pOrgsInIds[l][j].begin();
                iterIEnd = this->pOrgsInIds[l][j].end();

                iterA = this->pOrgsInAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint){
                        result.push_back(*iterI);
                    }
                    iterA++;
                }
                iterIStart = this->pOrgsAftIds[l][j].begin();
                iterIEnd = this->pOrgsAftIds[l][j].end();

                iterA = this->pOrgsAftAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint){ 
                        result.push_back(*iterI);
                    }
                    iterA++;
                }
            }
        }
        else
        {
            // Comparisons needed
            
            // Handle the partition that contains a: consider both originals and replicas, comparisons needed
            if (a == b)
            {
                // Special case when query overlaps only one partition, Lemma 3
                if (!foundzero && !foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if ((iter->first <= Q.end) && (Q.start <= iter->second))
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();

                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();

                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterIStart = this->pOrgsAftIds[l][a].begin();
                    iterIEnd = this->pOrgsAftIds[l][a].end();

                    iterA  = this->pOrgsAftAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) > secondAttrLowerConstraint){ 
                            result.push_back(*iterI);
                        }
                        iterA++;
                    }
                }
            }
            else
            {
                // Lemma 1
                if (!foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else
                {
                    iterIStart = this->pOrgsInIds[l][a].begin();
                    iterIEnd = this->pOrgsInIds[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) > secondAttrLowerConstraint){ 
                            result.push_back(*iterI);
                        }
                        iterA++;
                    }
                }

                iterI = this->pOrgsAftIds[l][a].begin();
                iterStart = this->pOrgsAftTimestamps[l][a].begin();
                iterEnd = this->pOrgsAftTimestamps[l][a].end();

                iterA = this->pOrgsAftAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if((*iterA) > secondAttrLowerConstraint){ 
                        result.push_back(*iterI);
                    }
                    iterA++;
                    iterI++;
                }
            }

            // Lemma 1, 3
            if (!foundzero)
            {
                iterI = this->pRepsInIds[l][a].begin();
                iterStart = this->pRepsInTimestamps[l][a].begin();
                iterEnd = this->pRepsInTimestamps[l][a].end();

                iterA = this->pRepsInAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if (Q.start <= iter->second)
                    {
                        if((*iterA) > secondAttrLowerConstraint){ 
                            result.push_back(*iterI);
                        }
                    }
                    iterA++;
                    iterI++;
                }
            }
            else
            {
                iterIStart = this->pRepsInIds[l][a].begin();
                iterIEnd = this->pRepsInIds[l][a].end();

                iterA = this->pRepsInAttrs[l][a].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint){ 
                        result.push_back(*iterI);
                    }
                    iterA++;
                }
            }

            iterIStart = this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();

            iterA = this->pRepsAftAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint){ 
                    result.push_back(*iterI);
                }
                iterA++;
            }

            if (a < b)
            {
                if (!foundone)
                {
                    // Handle the rest before the partition that contains b: consider only originals, no comparisons needed
                    for (auto j = a+1; j < b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();

                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }

                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();

                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }
                    }

                    // Handle the partition that contains b: consider only originals, comparisons needed
                    iterI = this->pOrgsInIds[l][b].begin();
                    iterStart = this->pOrgsInTimestamps[l][b].begin();
                    iterEnd = this->pOrgsInTimestamps[l][b].end();

                    iterA = this->pOrgsInAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                    iterI = this->pOrgsAftIds[l][b].begin();
                    iterStart = this->pOrgsAftTimestamps[l][b].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][b].end();
                    iterA = this->pOrgsAftAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else
                {
                    for (auto j = a+1; j <= b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();

                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }

                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();

                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }
                    }
                }
            }
            
            if ((!foundone) && (b%2)) //last bit of b is 1
                foundone = 1;
            if ((!foundzero) && (!(a%2))) //last bit of a is 0
                foundzero = 1;
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
    }
    
    // Handle root.
    if (foundone && foundzero)
    {
        // All contents are guaranteed to be results
        iterIStart = this->pOrgsInIds[this->numBits][0].begin();
        iterIEnd = this->pOrgsInIds[this->numBits][0].end();

        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
        {
            if((*iterA) > secondAttrLowerConstraint){ 
                result.push_back(*iterI);
            }
            iterA++;
        }
    }
    else
    {
        // Comparisons needed
        iterI = this->pOrgsInIds[this->numBits][0].begin();
        iterStart = this->pOrgsInTimestamps[this->numBits][0].begin();
        iterEnd = this->pOrgsInTimestamps[this->numBits][0].end();

        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iter = iterStart; iter != iterEnd; iter++)
        {
            if ((iter->first <= Q.end) && (Q.start <= iter->second))
            {
                if((*iterA) > secondAttrLowerConstraint){ 
                    result.push_back(*iterI);
                }
            }
            iterA++;
            iterI++;
        }
    }
}

void HINT_M_Dynamic_Second_Attr::executeTimeTravel_lowerthan(RangeQuery Q, int secondAttrUpperConstraint, vector<RecordId> &result) {
    vector<pair<Timestamp, Timestamp> >::iterator iter, iterStart, iterEnd;
    RelationIdIterator iterI, iterIStart, iterIEnd;
    vector<int>::iterator iterA, iterAStart, iterAEnd;
    Timestamp a = Q.start >> (this->maxBits-this->numBits); // prefix
    Timestamp b = Q.end   >> (this->maxBits-this->numBits); // prefix
    bool foundzero = false;
    bool foundone = false;
    

    for (auto l = 0; l < this->numBits; l++)
    {
        if (foundone && foundzero)
        {
            // Partition totally covers lowest-level partition range that includes query range
            // all contents are guaranteed to be results
            
            // Handle the partition that contains a: consider both originals and replicas
            iterIStart = this->pRepsInIds[l][a].begin();
            iterIEnd = this->pRepsInIds[l][a].end();

            iterA= this->pRepsInAttrs[l][a].begin();

            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) < secondAttrUpperConstraint){
                    result.push_back(*iterI);
                }
                iterA++;
            }

            iterIStart =this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();

            iterA= this->pRepsAftAttrs[l][a].begin();

            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) < secondAttrUpperConstraint){
                    result.push_back(*iterI);
                }
                iterA++;
            }
            
            // Handle rest: consider only originals
            for (auto j = a; j <= b; j++)
            {
                iterIStart = this->pOrgsInIds[l][j].begin();
                iterIEnd = this->pOrgsInIds[l][j].end();

                iterA = this->pOrgsInAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) < secondAttrUpperConstraint){
                        result.push_back(*iterI);
                    }
                    iterA++;
                }
                iterIStart = this->pOrgsAftIds[l][j].begin();
                iterIEnd = this->pOrgsAftIds[l][j].end();

                iterA = this->pOrgsAftAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) < secondAttrUpperConstraint){ 
                        result.push_back(*iterI);
                    }
                    iterA++;
                }
            }
        }
        else
        {
            // Comparisons needed
            
            // Handle the partition that contains a: consider both originals and replicas, comparisons needed
            if (a == b)
            {
                // Special case when query overlaps only one partition, Lemma 3
                if (!foundzero && !foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if ((Q.start <= iter->second))
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();

                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else if (foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();

                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else if (foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterIStart = this->pOrgsAftIds[l][a].begin();
                    iterIEnd = this->pOrgsAftIds[l][a].end();

                    iterA  = this->pOrgsAftAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) < secondAttrUpperConstraint){ 
                            result.push_back(*iterI);
                        }
                        iterA++;
                    }
                }
            }
            else
            {
                // Lemma 1
                if (!foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else
                {
                    iterIStart = this->pOrgsInIds[l][a].begin();
                    iterIEnd = this->pOrgsInIds[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) < secondAttrUpperConstraint){ 
                            result.push_back(*iterI);
                        }
                        iterA++;
                    }
                }

                iterI = this->pOrgsAftIds[l][a].begin();
                iterStart = this->pOrgsAftTimestamps[l][a].begin();
                iterEnd = this->pOrgsAftTimestamps[l][a].end();

                iterA = this->pOrgsAftAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if((*iterA) < secondAttrUpperConstraint){ 
                        result.push_back(*iterI);
                    }
                    iterA++;
                    iterI++;
                }
            }

            // Lemma 1, 3
            if (!foundzero)
            {
                iterI = this->pRepsInIds[l][a].begin();
                iterStart = this->pRepsInTimestamps[l][a].begin();
                iterEnd = this->pRepsInTimestamps[l][a].end();

                iterA = this->pRepsInAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if (Q.start <= iter->second)
                    {
                        if((*iterA) < secondAttrUpperConstraint){ 
                            result.push_back(*iterI);
                        }
                    }
                    iterA++;
                    iterI++;
                }
            }
            else
            {
                iterIStart = this->pRepsInIds[l][a].begin();
                iterIEnd = this->pRepsInIds[l][a].end();

                iterA = this->pRepsInAttrs[l][a].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) < secondAttrUpperConstraint){ 
                        result.push_back(*iterI);
                    }
                    iterA++;
                }
            }

            iterIStart = this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();

            iterA = this->pRepsAftAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) < secondAttrUpperConstraint){ 
                    result.push_back(*iterI);
                }
                iterA++;
            }

            if (a < b)
            {
                if (!foundone)
                {
                    // Handle the rest before the partition that contains b: consider only originals, no comparisons needed
                    for (auto j = a+1; j < b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();

                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }

                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();

                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }
                    }

                    // Handle the partition that contains b: consider only originals, comparisons needed
                    iterI = this->pOrgsInIds[l][b].begin();
                    iterStart = this->pOrgsInTimestamps[l][b].begin();
                    iterEnd = this->pOrgsInTimestamps[l][b].end();

                    iterA = this->pOrgsInAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                    iterI = this->pOrgsAftIds[l][b].begin();
                    iterStart = this->pOrgsAftTimestamps[l][b].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][b].end();
                    iterA = this->pOrgsAftAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else
                {
                    for (auto j = a+1; j <= b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();

                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) < secondAttrUpperConstraint){
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }

                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();

                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result.push_back(*iterI);
                            }
                            iterA++;
                        }
                    }
                }
            }
            
            if ((!foundone) && (b%2)) //last bit of b is 1
                foundone = 1;
            if ((!foundzero) && (!(a%2))) //last bit of a is 0
                foundzero = 1;
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
    }
    
    // Handle root.
    if (foundone && foundzero)
    {
        // All contents are guaranteed to be results
        iterIStart = this->pOrgsInIds[this->numBits][0].begin();
        iterIEnd = this->pOrgsInIds[this->numBits][0].end();

        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
        {
            if((*iterA) < secondAttrUpperConstraint){ 
                result.push_back(*iterI);
            }
            iterA++;
        }
    }
    else
    {
        // Comparisons needed
        iterI = this->pOrgsInIds[this->numBits][0].begin();
        iterStart = this->pOrgsInTimestamps[this->numBits][0].begin();
        iterEnd = this->pOrgsInTimestamps[this->numBits][0].end();

        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iter = iterStart; iter != iterEnd; iter++)
        {
            if ((iter->first <= Q.end) && (Q.start <= iter->second))
            {
                if((*iterA) < secondAttrUpperConstraint){ 
                    result.push_back(*iterI);
                }
            }
            iterA++;
            iterI++;
        }
    }
}
#else
size_t HINT_M_Dynamic_Second_Attr::execute_pureTimeTravel(RangeQuery Q)
{
    size_t result = 0;
    vector<pair<Timestamp, Timestamp> >::iterator iter, iterStart, iterEnd;
    RelationIdIterator iterI, iterIStart, iterIEnd;
    Timestamp a = Q.start >> (this->maxBits-this->numBits); // prefix
    Timestamp b = Q.end   >> (this->maxBits-this->numBits); // prefix
    bool foundzero = false;
    bool foundone = false;
    

    for (auto l = 0; l < this->numBits; l++)
    {
        if (foundone && foundzero)
        {
            // Partition totally covers lowest-level partition range that includes query range
            // all contents are guaranteed to be results
            
            // Handle the partition that contains a: consider both originals and replicas
            iterIStart = this->pRepsInIds[l][a].begin();
            iterIEnd = this->pRepsInIds[l][a].end();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                result ^= *iterI;
            iterIStart =this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                result ^= *iterI;
            
            // Handle rest: consider only originals
            for (auto j = a; j <= b; j++)
            {
                iterIStart = this->pOrgsInIds[l][j].begin();
                iterIEnd = this->pOrgsInIds[l][j].end();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    result ^= *iterI;
                iterIStart = this->pOrgsAftIds[l][j].begin();
                iterIEnd = this->pOrgsAftIds[l][j].end();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    result ^= *iterI;
            }
        }
        else
        {
            // Comparisons needed
            
            // Handle the partition that contains a: consider both originals and replicas, comparisons needed
            if (a == b)
            {
                // Special case when query overlaps only one partition, Lemma 3
                if (!foundzero && !foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if ((iter->first <= Q.end) && (Q.start <= iter->second))
                            result ^= *iterI;
                        iterI++;
                    }
                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                            result ^= *iterI;
                        iterI++;
                    }
                }
                else if (foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                            result ^= *iterI;
                        iterI++;
                    }
                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                            result ^= *iterI;
                        iterI++;
                    }
                }
                else if (foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                            result ^= *iterI;
                        iterI++;
                    }
                    iterIStart = this->pOrgsAftIds[l][a].begin();
                    iterIEnd = this->pOrgsAftIds[l][a].end();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        result ^= *iterI;
                }
            }
            else
            {
                // Lemma 1
                if (!foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                            result ^= *iterI;
                        iterI++;
                    }
                }
                else
                {
                    iterIStart = this->pOrgsInIds[l][a].begin();
                    iterIEnd = this->pOrgsInIds[l][a].end();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        result ^= *iterI;
                }
                iterI = this->pOrgsAftIds[l][a].begin();
                iterStart = this->pOrgsAftTimestamps[l][a].begin();
                iterEnd = this->pOrgsAftTimestamps[l][a].end();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    result ^= *iterI;
                    iterI++;
                }
            }

            // Lemma 1, 3
            if (!foundzero)
            {
                iterI = this->pRepsInIds[l][a].begin();
                iterStart = this->pRepsInTimestamps[l][a].begin();
                iterEnd = this->pRepsInTimestamps[l][a].end();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if (Q.start <= iter->second)
                        result ^= *iterI;
                    iterI++;
                }
            }
            else
            {
                iterIStart = this->pRepsInIds[l][a].begin();
                iterIEnd = this->pRepsInIds[l][a].end();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    result ^= *iterI;
            }

            iterIStart = this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                result ^= *iterI;

            if (a < b)
            {
                if (!foundone)
                {
                    // Handle the rest before the partition that contains b: consider only originals, no comparisons needed
                    for (auto j = a+1; j < b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                            result ^= *iterI;
                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                            result ^= *iterI;
                    }

                    // Handle the partition that contains b: consider only originals, comparisons needed
                    iterI = this->pOrgsInIds[l][b].begin();
                    iterStart = this->pOrgsInTimestamps[l][b].begin();
                    iterEnd = this->pOrgsInTimestamps[l][b].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                            result ^= *iterI;
                        iterI++;
                    }
                    iterI = this->pOrgsAftIds[l][b].begin();
                    iterStart = this->pOrgsAftTimestamps[l][b].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][b].end();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                            result ^= *iterI;
                        iterI++;
                    }
                }
                else
                {
                    for (auto j = a+1; j <= b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                            result ^= *iterI;
                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                            result ^= *iterI;
                    }
                }
            }
            
            if ((!foundone) && (b%2)) //last bit of b is 1
                foundone = 1;
            if ((!foundzero) && (!(a%2))) //last bit of a is 0
                foundzero = 1;
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
    }
    
    // Handle root.
    if (foundone && foundzero)
    {
        // All contents are guaranteed to be results
        iterIStart = this->pOrgsInIds[this->numBits][0].begin();
        iterIEnd = this->pOrgsInIds[this->numBits][0].end();
        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            result ^= *iterI;
    }
    else
    {
        // Comparisons needed
        iterI = this->pOrgsInIds[this->numBits][0].begin();
        iterStart = this->pOrgsInTimestamps[this->numBits][0].begin();
        iterEnd = this->pOrgsInTimestamps[this->numBits][0].end();
        for (iter = iterStart; iter != iterEnd; iter++)
        {
            if ((iter->first <= Q.end) && (Q.start <= iter->second))
                result ^= *iterI;
            iterI++;
        }
    }
    
    return result;
}

size_t HINT_M_Dynamic_Second_Attr::execute_rangeTimeTravel(RangeQuery Q, int secondAttrLowerConstraint, int secondAttrUpperConstraint)
{
    size_t result = 0;
    vector<pair<Timestamp, Timestamp> >::iterator iter, iterStart, iterEnd;
    RelationIdIterator iterI, iterIStart, iterIEnd;
    vector<int>::iterator iterA;
    Timestamp a = Q.start >> (this->maxBits-this->numBits); // prefix
    Timestamp b = Q.end   >> (this->maxBits-this->numBits); // prefix
    bool foundzero = false;
    bool foundone = false;
    

    for (auto l = 0; l < this->numBits; l++)
    {
        if (foundone && foundzero)
        {
            // Partition totally covers lowest-level partition range that includes query range
            // all contents are guaranteed to be results
            
            // Handle the partition that contains a: consider both originals and replicas
            iterIStart = this->pRepsInIds[l][a].begin();
            iterIEnd = this->pRepsInIds[l][a].end();
            iterA = this->pRepsInAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                    result ^= *iterI;
                }
                iterA++;
            }
            iterIStart =this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();
            iterA = this->pRepsAftAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                    result ^= *iterI;
                }
                iterA++;
            }
            
            // Handle rest: consider only originals
            for (auto j = a; j <= b; j++)
            {
                iterIStart = this->pOrgsInIds[l][j].begin();
                iterIEnd = this->pOrgsInIds[l][j].end();
                iterA = this->pOrgsInAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                        result ^= *iterI;
                    }
                    iterA++;
                }

                iterIStart = this->pOrgsAftIds[l][j].begin();
                iterIEnd = this->pOrgsAftIds[l][j].end();
                iterA = this->pOrgsAftAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                        result ^= *iterI;
                    }
                    iterA++;
                }
            }
        }
        else
        {
            // Comparisons needed
            
            // Handle the partition that contains a: consider both originals and replicas, comparisons needed
            if (a == b)
            {
                // Special case when query overlaps only one partition, Lemma 3
                if (!foundzero && !foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if ((iter->first <= Q.end) && (Q.start <= iter->second))
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();
                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();
                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterIStart = this->pOrgsAftIds[l][a].begin();
                    iterIEnd = this->pOrgsAftIds[l][a].end();
                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                            result ^= *iterI;
                        }
                        iterA++;
                    }
                }
            }
            else
            {
                // Lemma 1
                if (!foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else
                {
                    iterIStart = this->pOrgsInIds[l][a].begin();
                    iterIEnd = this->pOrgsInIds[l][a].end();
                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                            result ^= *iterI;
                        }
                        iterA++;
                    }
                }
                iterI = this->pOrgsAftIds[l][a].begin();
                iterStart = this->pOrgsAftTimestamps[l][a].begin();
                iterEnd = this->pOrgsAftTimestamps[l][a].end();
                iterA = this->pOrgsAftAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                        result ^= *iterI;
                    }
                    iterI++;
                    iterA++;
                }
            }

            // Lemma 1, 3
            if (!foundzero)
            {
                iterI = this->pRepsInIds[l][a].begin();
                iterStart = this->pRepsInTimestamps[l][a].begin();
                iterEnd = this->pRepsInTimestamps[l][a].end();
                iterA = this->pRepsInAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if (Q.start <= iter->second)
                    {
                        if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                            result ^= *iterI;
                        }
                    }
                    iterI++;
                    iterA++;
                }
            }
            else
            {
                iterIStart = this->pRepsInIds[l][a].begin();
                iterIEnd = this->pRepsInIds[l][a].end();
                iterA = this->pRepsInAttrs[l][a].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                        result ^= *iterI;
                    }
                    iterA++;
                }
            }

            iterIStart = this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();
            iterA = this->pRepsAftAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                    result ^= *iterI;
                }
                iterA++;
            }

            if (a < b)
            {
                if (!foundone)
                {
                    // Handle the rest before the partition that contains b: consider only originals, no comparisons needed
                    for (auto j = a+1; j < b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();
                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                            iterA++;
                        }
                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();
                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                            iterA++;
                        }
                    }

                    // Handle the partition that contains b: consider only originals, comparisons needed
                    iterI = this->pOrgsInIds[l][b].begin();
                    iterStart = this->pOrgsInTimestamps[l][b].begin();
                    iterEnd = this->pOrgsInTimestamps[l][b].end();
                    iterA = this->pOrgsInAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                    iterI = this->pOrgsAftIds[l][b].begin();
                    iterStart = this->pOrgsAftTimestamps[l][b].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][b].end();
                    iterA = this->pOrgsAftAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else
                {
                    for (auto j = a+1; j <= b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();
                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                            iterA++;
                        }
                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();
                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                                result ^= *iterI;
                            }
                            iterA++;
                        }
                    }
                }
            }
            
            if ((!foundone) && (b%2)) //last bit of b is 1
                foundone = 1;
            if ((!foundzero) && (!(a%2))) //last bit of a is 0
                foundzero = 1;
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
    }
    
    // Handle root.
    if (foundone && foundzero)
    {
        // All contents are guaranteed to be results
        iterIStart = this->pOrgsInIds[this->numBits][0].begin();
        iterIEnd = this->pOrgsInIds[this->numBits][0].end();
        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
        {
            if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                result ^= *iterI;
            }
            iterA++;
        }
    }
    else
    {
        // Comparisons needed
        iterI = this->pOrgsInIds[this->numBits][0].begin();
        iterStart = this->pOrgsInTimestamps[this->numBits][0].begin();
        iterEnd = this->pOrgsInTimestamps[this->numBits][0].end();
        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iter = iterStart; iter != iterEnd; iter++)
        {
            if ((iter->first <= Q.end) && (Q.start <= iter->second))
            {
                if((*iterA) > secondAttrLowerConstraint && (*iterA) < secondAttrUpperConstraint){
                    result ^= *iterI;
                }
            }
            iterI++;
            iterA++;
        }
    }
    
    return result;
}

size_t HINT_M_Dynamic_Second_Attr::executeTimeTravel_greaterthan(RangeQuery Q, int secondAttrLowerConstraint)
{
    size_t result = 0;
    vector<pair<Timestamp, Timestamp> >::iterator iter, iterStart, iterEnd;
    RelationIdIterator iterI, iterIStart, iterIEnd;
    vector<int>::iterator iterA, iterAStart, iterAEnd;
    Timestamp a = Q.start >> (this->maxBits-this->numBits); // prefix
    Timestamp b = Q.end   >> (this->maxBits-this->numBits); // prefix
    bool foundzero = false;
    bool foundone = false;
    

    for (auto l = 0; l < this->numBits; l++)
    {
        if (foundone && foundzero)
        {
            // Partition totally covers lowest-level partition range that includes query range
            // all contents are guaranteed to be results
            
            // Handle the partition that contains a: consider both originals and replicas
            iterIStart = this->pRepsInIds[l][a].begin();
            iterIEnd = this->pRepsInIds[l][a].end();

            iterA= this->pRepsInAttrs[l][a].begin();

            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint){
                    result ^= *iterI;
                }
                iterA++;
            }

            iterIStart =this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();

            iterA= this->pRepsAftAttrs[l][a].begin();

            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint){
                    result ^= *iterI;
                }
                iterA++;
            }
            
            // Handle rest: consider only originals
            for (auto j = a; j <= b; j++)
            {
                iterIStart = this->pOrgsInIds[l][j].begin();
                iterIEnd = this->pOrgsInIds[l][j].end();

                iterA = this->pOrgsInAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint){
                        result ^= *iterI;
                    }
                    iterA++;
                }
                iterIStart = this->pOrgsAftIds[l][j].begin();
                iterIEnd = this->pOrgsAftIds[l][j].end();

                iterA = this->pOrgsAftAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint){ 
                        result ^= *iterI;
                    }
                    iterA++;
                }
            }
        }
        else
        {
            // Comparisons needed
            
            // Handle the partition that contains a: consider both originals and replicas, comparisons needed
            if (a == b)
            {
                // Special case when query overlaps only one partition, Lemma 3
                if (!foundzero && !foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if ((iter->first <= Q.end) && (Q.start <= iter->second))
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();

                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();

                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterIStart = this->pOrgsAftIds[l][a].begin();
                    iterIEnd = this->pOrgsAftIds[l][a].end();

                    iterA  = this->pOrgsAftAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) > secondAttrLowerConstraint){ 
                            result ^= *iterI;
                        }
                        iterA++;
                    }
                }
            }
            else
            {
                // Lemma 1
                if (!foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else
                {
                    iterIStart = this->pOrgsInIds[l][a].begin();
                    iterIEnd = this->pOrgsInIds[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) > secondAttrLowerConstraint){ 
                            result ^= *iterI;
                        }
                        iterA++;
                    }
                }

                iterI = this->pOrgsAftIds[l][a].begin();
                iterStart = this->pOrgsAftTimestamps[l][a].begin();
                iterEnd = this->pOrgsAftTimestamps[l][a].end();

                iterA = this->pOrgsAftAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if((*iterA) > secondAttrLowerConstraint){ 
                        result ^= *iterI;
                    }
                    iterA++;
                    iterI++;
                }
            }

            // Lemma 1, 3
            if (!foundzero)
            {
                iterI = this->pRepsInIds[l][a].begin();
                iterStart = this->pRepsInTimestamps[l][a].begin();
                iterEnd = this->pRepsInTimestamps[l][a].end();

                iterA = this->pRepsInAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if (Q.start <= iter->second)
                    {
                        if((*iterA) > secondAttrLowerConstraint){ 
                            result ^= *iterI;
                        }
                    }
                    iterA++;
                    iterI++;
                }
            }
            else
            {
                iterIStart = this->pRepsInIds[l][a].begin();
                iterIEnd = this->pRepsInIds[l][a].end();

                iterA = this->pRepsInAttrs[l][a].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) > secondAttrLowerConstraint){ 
                        result ^= *iterI;
                    }
                    iterA++;
                }
            }

            iterIStart = this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();

            iterA = this->pRepsAftAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) > secondAttrLowerConstraint){ 
                    result ^= *iterI;
                }
                iterA++;
            }

            if (a < b)
            {
                if (!foundone)
                {
                    // Handle the rest before the partition that contains b: consider only originals, no comparisons needed
                    for (auto j = a+1; j < b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();

                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                            iterA++;
                        }

                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();

                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                            iterA++;
                        }
                    }

                    // Handle the partition that contains b: consider only originals, comparisons needed
                    iterI = this->pOrgsInIds[l][b].begin();
                    iterStart = this->pOrgsInTimestamps[l][b].begin();
                    iterEnd = this->pOrgsInTimestamps[l][b].end();

                    iterA = this->pOrgsInAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                    iterI = this->pOrgsAftIds[l][b].begin();
                    iterStart = this->pOrgsAftTimestamps[l][b].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][b].end();
                    iterA = this->pOrgsAftAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else
                {
                    for (auto j = a+1; j <= b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();

                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                            iterA++;
                        }

                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();

                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) > secondAttrLowerConstraint){ 
                                result ^= *iterI;
                            }
                            iterA++;
                        }
                    }
                }
            }
            
            if ((!foundone) && (b%2)) //last bit of b is 1
                foundone = 1;
            if ((!foundzero) && (!(a%2))) //last bit of a is 0
                foundzero = 1;
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
    }
    
    // Handle root.
    if (foundone && foundzero)
    {
        // All contents are guaranteed to be results
        iterIStart = this->pOrgsInIds[this->numBits][0].begin();
        iterIEnd = this->pOrgsInIds[this->numBits][0].end();

        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
        {
            if((*iterA) > secondAttrLowerConstraint){ 
                result ^= *iterI;
            }
            iterA++;
        }
    }
    else
    {
        // Comparisons needed
        iterI = this->pOrgsInIds[this->numBits][0].begin();
        iterStart = this->pOrgsInTimestamps[this->numBits][0].begin();
        iterEnd = this->pOrgsInTimestamps[this->numBits][0].end();

        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iter = iterStart; iter != iterEnd; iter++)
        {
            if ((iter->first <= Q.end) && (Q.start <= iter->second))
            {
                if((*iterA) > secondAttrLowerConstraint){ 
                    result ^= *iterI;
                }
            }
            iterA++;
            iterI++;
        }
    }
    
    return result;
}

size_t HINT_M_Dynamic_Second_Attr::executeTimeTravel_lowerthan(RangeQuery Q, int secondAttrUpperConstraint)

{
    size_t result = 0;
    vector<pair<Timestamp, Timestamp> >::iterator iter, iterStart, iterEnd;
    RelationIdIterator iterI, iterIStart, iterIEnd;
    vector<int>::iterator iterA, iterAStart, iterAEnd;
    Timestamp a = Q.start >> (this->maxBits-this->numBits); // prefix
    Timestamp b = Q.end   >> (this->maxBits-this->numBits); // prefix
    bool foundzero = false;
    bool foundone = false;
    

    for (auto l = 0; l < this->numBits; l++)
    {
        if (foundone && foundzero)
        {
            // Partition totally covers lowest-level partition range that includes query range
            // all contents are guaranteed to be results
            
            // Handle the partition that contains a: consider both originals and replicas
            iterIStart = this->pRepsInIds[l][a].begin();
            iterIEnd = this->pRepsInIds[l][a].end();

            iterA= this->pRepsInAttrs[l][a].begin();

            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) < secondAttrUpperConstraint){
                    result ^= *iterI;
                }
                iterA++;
            }

            iterIStart =this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();

            iterA= this->pRepsAftAttrs[l][a].begin();

            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) < secondAttrUpperConstraint){
                    result ^= *iterI;
                }
                iterA++;
            }
            
            // Handle rest: consider only originals
            for (auto j = a; j <= b; j++)
            {
                iterIStart = this->pOrgsInIds[l][j].begin();
                iterIEnd = this->pOrgsInIds[l][j].end();

                iterA = this->pOrgsInAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) < secondAttrUpperConstraint){
                        result ^= *iterI;
                    }
                    iterA++;
                }
                iterIStart = this->pOrgsAftIds[l][j].begin();
                iterIEnd = this->pOrgsAftIds[l][j].end();

                iterA = this->pOrgsAftAttrs[l][j].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) < secondAttrUpperConstraint){ 
                        result ^= *iterI;
                    }
                    iterA++;
                }
            }
        }
        else
        {
            // Comparisons needed
            
            // Handle the partition that contains a: consider both originals and replicas, comparisons needed
            if (a == b)
            {
                // Special case when query overlaps only one partition, Lemma 3
                if (!foundzero && !foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if ((Q.start <= iter->second))
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 

                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();

                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterI = this->pOrgsAftIds[l][a].begin();
                    iterStart = this->pOrgsAftTimestamps[l][a].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][a].end();

                    iterA = this->pOrgsAftAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                }
                else if (foundone)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }

                    iterIStart = this->pOrgsAftIds[l][a].begin();
                    iterIEnd = this->pOrgsAftIds[l][a].end();

                    iterA  = this->pOrgsAftAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) < secondAttrUpperConstraint){ 
                            result ^= *iterI;
                        }
                        iterA++;
                    }
                }
            }
            else
            {
                // Lemma 1
                if (!foundzero)
                {
                    iterI = this->pOrgsInIds[l][a].begin();
                    iterStart = this->pOrgsInTimestamps[l][a].begin();
                    iterEnd = this->pOrgsInTimestamps[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (Q.start <= iter->second)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else
                {
                    iterIStart = this->pOrgsInIds[l][a].begin();
                    iterIEnd = this->pOrgsInIds[l][a].end();

                    iterA = this->pOrgsInAttrs[l][a].begin();
                    for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                    {
                        if((*iterA) < secondAttrUpperConstraint){ 
                            result ^= *iterI;
                        }
                        iterA++;
                    }
                }

                iterI = this->pOrgsAftIds[l][a].begin();
                iterStart = this->pOrgsAftTimestamps[l][a].begin();
                iterEnd = this->pOrgsAftTimestamps[l][a].end();

                iterA = this->pOrgsAftAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if((*iterA) < secondAttrUpperConstraint){ 
                        result ^= *iterI;
                    }
                    iterA++;
                    iterI++;
                }
            }

            // Lemma 1, 3
            if (!foundzero)
            {
                iterI = this->pRepsInIds[l][a].begin();
                iterStart = this->pRepsInTimestamps[l][a].begin();
                iterEnd = this->pRepsInTimestamps[l][a].end();

                iterA = this->pRepsInAttrs[l][a].begin();
                for (iter = iterStart; iter != iterEnd; iter++)
                {
                    if (Q.start <= iter->second)
                    {
                        if((*iterA) < secondAttrUpperConstraint){ 
                            result ^= *iterI;
                        }
                    }
                    iterA++;
                    iterI++;
                }
            }
            else
            {
                iterIStart = this->pRepsInIds[l][a].begin();
                iterIEnd = this->pRepsInIds[l][a].end();

                iterA = this->pRepsInAttrs[l][a].begin();
                for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                {
                    if((*iterA) < secondAttrUpperConstraint){ 
                        result ^= *iterI;
                    }
                    iterA++;
                }
            }

            iterIStart = this->pRepsAftIds[l][a].begin();
            iterIEnd = this->pRepsAftIds[l][a].end();

            iterA = this->pRepsAftAttrs[l][a].begin();
            for (iterI = iterIStart; iterI != iterIEnd; iterI++)
            {
                if((*iterA) < secondAttrUpperConstraint){ 
                    result ^= *iterI;
                }
                iterA++;
            }

            if (a < b)
            {
                if (!foundone)
                {
                    // Handle the rest before the partition that contains b: consider only originals, no comparisons needed
                    for (auto j = a+1; j < b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();

                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                            iterA++;
                        }

                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();

                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                            iterA++;
                        }
                    }

                    // Handle the partition that contains b: consider only originals, comparisons needed
                    iterI = this->pOrgsInIds[l][b].begin();
                    iterStart = this->pOrgsInTimestamps[l][b].begin();
                    iterEnd = this->pOrgsInTimestamps[l][b].end();

                    iterA = this->pOrgsInAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterI++;
                        iterA++;
                    }
                    iterI = this->pOrgsAftIds[l][b].begin();
                    iterStart = this->pOrgsAftTimestamps[l][b].begin();
                    iterEnd = this->pOrgsAftTimestamps[l][b].end();
                    iterA = this->pOrgsAftAttrs[l][b].begin();
                    for (iter = iterStart; iter != iterEnd; iter++)
                    {
                        if (iter->first <= Q.end)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                        }
                        iterA++;
                        iterI++;
                    }
                }
                else
                {
                    for (auto j = a+1; j <= b; j++)
                    {
                        iterIStart = this->pOrgsInIds[l][j].begin();
                        iterIEnd = this->pOrgsInIds[l][j].end();

                        iterA = this->pOrgsInAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                            iterA++;
                        }

                        iterIStart = this->pOrgsAftIds[l][j].begin();
                        iterIEnd = this->pOrgsAftIds[l][j].end();

                        iterA = this->pOrgsAftAttrs[l][j].begin();
                        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
                        {
                            if((*iterA) < secondAttrUpperConstraint){ 
                                result ^= *iterI;
                            }
                            iterA++;
                        }
                    }
                }
            }
            
            if ((!foundone) && (b%2)) //last bit of b is 1
                foundone = 1;
            if ((!foundzero) && (!(a%2))) //last bit of a is 0
                foundzero = 1;
        }
        a >>= 1; // a = a div 2
        b >>= 1; // b = b div 2
    }
    
    // Handle root.
    if (foundone && foundzero)
    {
        // All contents are guaranteed to be results
        iterIStart = this->pOrgsInIds[this->numBits][0].begin();
        iterIEnd = this->pOrgsInIds[this->numBits][0].end();

        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iterI = iterIStart; iterI != iterIEnd; iterI++)
        {
            if((*iterA) < secondAttrUpperConstraint){ 
                result ^= *iterI;
            }
            iterA++;
        }
    }
    else
    {
        // Comparisons needed
        iterI = this->pOrgsInIds[this->numBits][0].begin();
        iterStart = this->pOrgsInTimestamps[this->numBits][0].begin();
        iterEnd = this->pOrgsInTimestamps[this->numBits][0].end();

        iterA = this->pOrgsInAttrs[this->numBits][0].begin();
        for (iter = iterStart; iter != iterEnd; iter++)
        {
            if ((iter->first <= Q.end) && (Q.start <= iter->second))
            {
                if((*iterA) < secondAttrUpperConstraint){ 
                    result ^= *iterI;
                }
            }
            iterA++;
            iterI++;
        }
    }
    
    return result;
}
#endif

// Updating
void HINT_M_Dynamic_Second_Attr::insert(const Record &r) {  
    // Check if the partitions where r will ne inserted already exist.
    if (this->gend >= r.end)
    {
        this->updatePartitions(r);
    }
    else    // Need to grow the index
    {
        this->numBits = ceil(log2(ceil((r.end-this->gstart)/(float)this->leafPartitionExtent)));
        this->gend = this->leafPartitionExtent*pow(2, this->numBits);
        this->maxBits = int(log2(this->gend-this->gstart)+1);
        this->height = this->numBits+1;
                
        // Grow - increase the height of the index.
        this->pOrgsInIds.resize(this->height);
        this->pOrgsInTimestamps.resize(this->height);
        this->pOrgsAftIds.resize(this->height);
        this->pOrgsAftTimestamps.resize(this->height);
        this->pRepsInIds.resize(this->height);
        this->pRepsInTimestamps.resize(this->height);
        this->pRepsAftIds.resize(this->height);
        this->pRepsAftTimestamps.resize(this->height);

        this->pOrgsInAttrs.resize(this->height);
        this->pOrgsAftAttrs.resize(this->height);
        this->pRepsInAttrs.resize(this->height);
        this->pRepsAftAttrs.resize(this->height);

        for (auto l = 0; l < this->height; l++)
        {
            auto cnt = (int)(pow(2, this->numBits-l));

            this->pOrgsInIds[l].resize(cnt);
            this->pOrgsInTimestamps[l].resize(cnt);
            this->pOrgsAftIds[l].resize(cnt);
            this->pOrgsAftTimestamps[l].resize(cnt);
            this->pRepsInIds[l].resize(cnt);
            this->pRepsInTimestamps[l].resize(cnt);
            this->pRepsAftIds[l].resize(cnt);
            this->pRepsAftTimestamps[l].resize(cnt);

            this->pOrgsInAttrs[l].resize(cnt);
            this->pOrgsAftAttrs[l].resize(cnt);
            this->pRepsInAttrs[l].resize(cnt);
            this->pRepsAftAttrs[l].resize(cnt);
        }
        this->updatePartitions(r);
    }
    
    this->numIndexedRecords++;
}

void HINT_M_Dynamic_Second_Attr::remove(const Record &r) {
    // Use start/end to compute which partitions to search (like updatePartitions)
    int level = 0;
    Timestamp a = r.start >> (this->maxBits-this->numBits);
    Timestamp b = r.end   >> (this->maxBits-this->numBits);
    Timestamp prevb;
    int firstfound = 0, lastfound = 0;
    
    while (level < this->height && a <= b) {
        if (a%2) {
            if (firstfound) {
                if ((a == b) && (!lastfound)) {
                    auto& ids = this->pRepsInIds[level][a];
                    for (size_t i = 0; i < ids.size(); i++) {
                        if (ids[i] == r.id) {
                            ids[i] = ids.back(); ids.pop_back();
                            auto& ts = this->pRepsInTimestamps[level][a];
                            ts[i] = ts.back(); ts.pop_back();
                            auto& attrs = this->pRepsInAttrs[level][a];
                            attrs[i] = attrs.back(); attrs.pop_back();
                            break;
                        }
                    }
                    lastfound = 1;
                }
                else {
                    auto& ids = this->pRepsAftIds[level][a];
                    for (size_t i = 0; i < ids.size(); i++) {
                        if (ids[i] == r.id) {
                            ids[i] = ids.back(); ids.pop_back();
                            auto& ts = this->pRepsAftTimestamps[level][a];
                            ts[i] = ts.back(); ts.pop_back();
                            auto& attrs = this->pRepsAftAttrs[level][a];
                            attrs[i] = attrs.back(); attrs.pop_back();
                            break;
                        }
                    }
                }
            }
            else {
                if ((a == b) && (!lastfound)) {
                    auto& ids = this->pOrgsInIds[level][a];
                    for (size_t i = 0; i < ids.size(); i++) {
                        if (ids[i] == r.id) {
                            ids[i] = ids.back(); ids.pop_back();
                            auto& ts = this->pOrgsInTimestamps[level][a];
                            ts[i] = ts.back(); ts.pop_back();
                            auto& attrs = this->pOrgsInAttrs[level][a];
                            attrs[i] = attrs.back(); attrs.pop_back();
                            break;
                        }
                    }
                }
                else {
                    auto& ids = this->pOrgsAftIds[level][a];
                    for (size_t i = 0; i < ids.size(); i++) {
                        if (ids[i] == r.id) {
                            ids[i] = ids.back(); ids.pop_back();
                            auto& ts = this->pOrgsAftTimestamps[level][a];
                            ts[i] = ts.back(); ts.pop_back();
                            auto& attrs = this->pOrgsAftAttrs[level][a];
                            attrs[i] = attrs.back(); attrs.pop_back();
                            break;
                        }
                    }
                }
                firstfound = 1;
            }
            a++;
        }
        if (!(b%2)) {
            prevb = b;
            b--;
            if ((!firstfound) && b < a) {
                if (!lastfound) {
                    auto& ids = this->pOrgsInIds[level][prevb];
                    for (size_t i = 0; i < ids.size(); i++) {
                        if (ids[i] == r.id) {
                            ids[i] = ids.back(); ids.pop_back();
                            auto& ts = this->pOrgsInTimestamps[level][prevb];
                            ts[i] = ts.back(); ts.pop_back();
                            auto& attrs = this->pOrgsInAttrs[level][prevb];
                            attrs[i] = attrs.back(); attrs.pop_back();
                            break;
                        }
                    }
                }
                else {
                    auto& ids = this->pOrgsAftIds[level][prevb];
                    for (size_t i = 0; i < ids.size(); i++) {
                        if (ids[i] == r.id) {
                            ids[i] = ids.back(); ids.pop_back();
                            auto& ts = this->pOrgsAftTimestamps[level][prevb];
                            ts[i] = ts.back(); ts.pop_back();
                            auto& attrs = this->pOrgsAftAttrs[level][prevb];
                            attrs[i] = attrs.back(); attrs.pop_back();
                            break;
                        }
                    }
                }
            }
            else {
                if (!lastfound) {
                    auto& ids = this->pRepsInIds[level][prevb];
                    for (size_t i = 0; i < ids.size(); i++) {
                        if (ids[i] == r.id) {
                            ids[i] = ids.back(); ids.pop_back();
                            auto& ts = this->pRepsInTimestamps[level][prevb];
                            ts[i] = ts.back(); ts.pop_back();
                            auto& attrs = this->pRepsInAttrs[level][prevb];
                            attrs[i] = attrs.back(); attrs.pop_back();
                            break;
                        }
                    }
                    lastfound = 1;
                }
                else {
                    auto& ids = this->pRepsAftIds[level][prevb];
                    for (size_t i = 0; i < ids.size(); i++) {
                        if (ids[i] == r.id) {
                            ids[i] = ids.back(); ids.pop_back();
                            auto& ts = this->pRepsAftTimestamps[level][prevb];
                            ts[i] = ts.back(); ts.pop_back();
                            auto& attrs = this->pRepsAftAttrs[level][prevb];
                            attrs[i] = attrs.back(); attrs.pop_back();
                            break;
                        }
                    }
                }
            }
        }
        a >>= 1;
        b >>= 1;
        level++;
    }
}
