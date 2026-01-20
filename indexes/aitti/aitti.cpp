#include "aitti.h"
#include <iomanip>
#include <functional>


inline bool CompareByATlIdBI(const Record& a, const Record& b) {
    if (a.start != b.start) return a.start < b.start;
    if (a.end != b.end) return a.end < b.end;
    return a.id < b.id;        
}

AITTINode::AITTINode() {
    this->minAttr = INT_MAX;
    this->maxAttr = INT_MIN;
    this->left = NULL;
    this->right = NULL;
    this->usesRish = false;
    this->rish = NULL;
}

AITTINode::AITTINode(Timestamp center, unsigned int level) {
    this->minAttr = INT_MAX;
    this->maxAttr = INT_MIN;
    this->center = center;
    this->left = NULL;
    this->right = NULL;
    this->level = level;
    this->usesRish = false;
    this->rish = NULL;
}

AITTINode::AITTINode(const unsigned int level, RelationIterator iterBegin, RelationIterator iterEnd, unsigned int sample_size) {
    Relation recordsL;
    this->level = level;
    this->left = NULL;
    this->right = NULL;
    this->usesRish = false;
    this->rish = NULL;
    
    auto attr_minmax = minmax_element(iterBegin, iterEnd, [](const Record &a, const Record &b) { return a.secondAttr < b.secondAttr; });
    this->minAttr = attr_minmax.first->secondAttr;
    this->maxAttr = attr_minmax.second->secondAttr;
    
    auto n = (iterEnd-iterBegin);
    vector<Timestamp> all_endpoints;
    if (n > sample_size) {
        srand(time(NULL));
        all_endpoints.reserve(sample_size * 2);
        for (auto i = 0; i < sample_size; i++) {
            auto iter = (iterBegin+rand()%n);
            all_endpoints.push_back(iter->start);
            all_endpoints.push_back(iter->end);
        }
    }
    else {
        all_endpoints.reserve(n * 2);
        for (auto iter = iterBegin; iter != iterEnd; iter++) {
            all_endpoints.push_back(iter->start);
            all_endpoints.push_back(iter->end);
        }
    }
    sort(all_endpoints.begin(), all_endpoints.end());
    
    this->center = all_endpoints[all_endpoints.size() / 2];
    
    RelationIterator pivot = lower_bound(iterBegin, iterEnd, Record(0, center, center));
    Relation nodeRecords;
    nodeRecords.reserve(n);
    
    recordsL.reserve(pivot-iterBegin);
    for (auto iter = iterBegin; iter != pivot; iter++) {
        if (iter->end >= this->center)
            nodeRecords.emplace_back(iter->id, iter->start, iter->end, iter->secondAttr);
        else
            recordsL.emplace_back(iter->id, iter->start, iter->end, iter->secondAttr);
    }
    
    Relation recordsR;
    recordsR.reserve(iterEnd-pivot);
    for (auto iter = pivot; iter != iterEnd; iter++) {
        if (iter->start <= this->center)
            nodeRecords.emplace_back(iter->id, iter->start, iter->end, iter->secondAttr);
        else
            recordsR.emplace_back(iter->id, iter->start, iter->end, iter->secondAttr);
    }

    if (!nodeRecords.empty()) {
        sort(nodeRecords.begin(), nodeRecords.end(), CompareRecordsBySecondAttr);
        
        if (nodeRecords.size() > VECTORIZATION_THRESHOLD) {
            this->usesRish = true;
            Relation twoChaiRecords;
            twoChaiRecords.reserve(nodeRecords.size());
            for (const auto& r : nodeRecords) {
                twoChaiRecords.emplace_back(r.id, r.secondAttr, r.start, r.end);
            }
            sort(twoChaiRecords.begin(), twoChaiRecords.end(), CompareByATlIdBI);
            this->rish = new Rish(twoChaiRecords);
        } else {
            this->usesRish = false;
            this->starts = new vector<Timestamp>();
            this->ends = new vector<Timestamp>();
            
            bA.reserve(nodeRecords.size());
            starts->reserve(nodeRecords.size());
            ends->reserve(nodeRecords.size());
            
            for (const auto& r : nodeRecords) {
                bA.emplace_back(r.id, r.secondAttr);
                starts->push_back(r.start);
                ends->push_back(r.end);
            }
        }
    }

    if (!recordsL.empty())
        this->left = new AITTINode(this->level+1, recordsL.begin(), recordsL.end(), sample_size);
    else
        this->left = NULL;
    
    if (!recordsR.empty())
        this->right = new AITTINode(this->level+1, recordsR.begin(), recordsR.end(), sample_size);
    else
        this->right = NULL;
}

AITTINode::AITTINode(const unsigned int level, vector<RecordPlus>::const_iterator iterBegin, vector<RecordPlus>::const_iterator iterEnd) {
    vector<RecordPlus> recordsL;
    this->level = level;
    this->left = NULL;
    this->right = NULL;
    this->usesRish = false;
    this->rish = NULL;
    
    auto attr_minmax = minmax_element(iterBegin, iterEnd, [](const RecordPlus &a, const RecordPlus &b) { return a.secondAttr < b.secondAttr; });
    this->minAttr = attr_minmax.first->secondAttr;
    this->maxAttr = attr_minmax.second->secondAttr;
    
    this->center = (iterBegin + (iterEnd-iterBegin) / 2)->first;
    
    auto pivot = lower_bound(iterBegin, iterEnd, RecordPlus(0, center, center));
    Relation nodeRecords;
    
    for (auto iter = iterBegin; iter != pivot; iter++) {
        if ((iter->type) && (iter->second >= this->center))
            nodeRecords.emplace_back(iter->id, iter->first, iter->second, iter->secondAttr);
        else
            recordsL.emplace_back(iter->id, iter->first, iter->second, iter->secondAttr, iter->type);
    }
    
    vector<RecordPlus> recordsR;
    for (auto iter = pivot; iter != iterEnd; iter++) {
        if ((!iter->type) && (iter->second <= this->center))
            continue;
        else if ((iter->type) && (iter->first <= this->center))
            nodeRecords.emplace_back(iter->id, iter->first, iter->second, iter->secondAttr);
        else
            recordsR.emplace_back(iter->id, iter->first, iter->second, iter->secondAttr, iter->type);
    }

    if (!nodeRecords.empty()) {
        sort(nodeRecords.begin(), nodeRecords.end(), CompareRecordsBySecondAttr);
        
        if (nodeRecords.size() > VECTORIZATION_THRESHOLD) {
            this->usesRish = true;
            Relation twoChaiRecords;
            twoChaiRecords.reserve(nodeRecords.size());
            for (const auto& r : nodeRecords) {
                twoChaiRecords.emplace_back(r.id, r.secondAttr, r.start, r.end);
            }
            sort(twoChaiRecords.begin(), twoChaiRecords.end(), CompareByATlIdBI);
            this->rish = new Rish(twoChaiRecords);
        } else {
            this->usesRish = false;
            this->starts = new vector<Timestamp>();
            this->ends = new vector<Timestamp>();
            
            bA.reserve(nodeRecords.size());
            starts->reserve(nodeRecords.size());
            ends->reserve(nodeRecords.size());
            
            for (const auto& r : nodeRecords) {
                bA.emplace_back(r.id, r.secondAttr);
                starts->push_back(r.start);
                ends->push_back(r.end);
            }
        }
    }

    if (!recordsL.empty())
        this->left = new AITTINode(this->level+1, recordsL.begin(), recordsL.end());
    else
        this->left = NULL;
    
    if (!recordsR.empty())
        this->right = new AITTINode(this->level+1, recordsR.begin(), recordsR.end());
    else
        this->right = NULL;
}

AITTINode::~AITTINode() {
    if (this->left)
        delete this->left;
    
    if (this->right)
        delete this->right;
    
    if (this->usesRish) {
        if (this->rish)
            delete this->rish;
    } else {
        if (this->starts) {
            delete this->starts;
            delete this->ends;
        }
    }
}

size_t AITTINode::size() const {
    if (usesRish) {
        if (!rish || !rish->root) return 0;
        size_t count = 0;
        vector<RishNode*> st;
        st.push_back(rish->root);
        while (!st.empty()) {
            RishNode* n = st.back();
            st.pop_back();
            count += n->ids.size();
            for (auto child : n->children)
                st.push_back(child);
        }
        return count;
    } else {
        return bA.size();
    }
}

void AITTI::remove(const Record &r) {
    AITTINode* curr = this->root;
    while (curr) {
        if (r.start <= curr->center && curr->center <= r.end) {
            curr->remove(r);
            return;
        }
        if (r.end < curr->center)
            curr = curr->left;
        else
            curr = curr->right;
    }
}

void AITTINode::remove(const Record &r) {
    if (usesRish) {
        if (rish) {
            Record rec(r.id, r.secondAttr, r.start, r.end);
            rish->remove(rec);
        }
    } else if (!bA.empty()) {
        auto lo = lower_bound(bA.begin(), bA.end(), r.secondAttr,
            [](const RecordAttr& ra, int val) { return ra.secondAttr < val; });
        
        for (auto it = lo; it != bA.end() && it->secondAttr == r.secondAttr; ++it) {
            if (it->id == r.id) {
                size_t idx = it - bA.begin();
                bA.erase(it);
                starts->erase(starts->begin() + idx);
                ends->erase(ends->begin() + idx);
                break;
            }
        }
    }
}

void AITTINode::insert(const Record &r) {
    if (usesRish) {
        Record rec(r.id, r.secondAttr, r.start, r.end);
        rish->insert(rec);
    } else {
        if (!starts) {
            starts = new vector<Timestamp>();
            ends = new vector<Timestamp>();
        }
        
        auto pos = lower_bound(bA.begin(), bA.end(), r.secondAttr, [](const RecordAttr& ra, int val) { return ra.secondAttr < val; });
        size_t idx = pos - bA.begin();
        
        bA.insert(pos, RecordAttr(r.id, r.secondAttr));
        starts->insert(starts->begin() + idx, r.start);
        ends->insert(ends->begin() + idx, r.end);
        
        if (bA.size() > VECTORIZATION_THRESHOLD) {
            Relation twoChaiRecords;
            twoChaiRecords.reserve(bA.size());
            for (size_t i = 0; i < bA.size(); i++) 
                twoChaiRecords.emplace_back(bA[i].id, bA[i].secondAttr, (*starts)[i], (*ends)[i]);

            sort(twoChaiRecords.begin(), twoChaiRecords.end(), CompareByATlIdBI);
            
            bA.clear();
            bA.shrink_to_fit();
            delete starts;
            delete ends;
            
            usesRish = true;
            rish = new Rish(twoChaiRecords);
        }
    }
}

AITTI::AITTI(const vector<RecordPlus> &R) {
    this->D_aitti = 0;
    this->root = new AITTINode(0, R.begin(), R.end());
}

AITTI::AITTI(const Relation &R, unsigned int sample_size) {
    this->D_aitti = 0;
    this->root = new AITTINode(0, R.begin(), R.end(), sample_size);
}

AITTI::AITTI() {
    this->D_aitti = 0;
    this->root = nullptr;
}

AITTI::~AITTI() {
    delete this->root;
}

void AITTI::update_domain(Timestamp D) {
    if (D <= this->D_aitti)
        return;
    Timestamp target = (D % 2 != 0) ? D : (D - 1);
    if (target < 1)
        return;

    if (!this->root) {
        this->root = new AITTINode(target, 0);
        this->D_aitti = 2 * target - 1;
        return;
    }
    if (this->root->center >= target) {
        this->D_aitti = 2 * target - 1;
        return;
    }

    while (this->root->center < target) {
        AITTINode* new_root = new AITTINode(this->root->center * 2 + 1, this->root->level);
        new_root->left = this->root;
        new_root->minAttr = this->root->minAttr;
        new_root->maxAttr = this->root->maxAttr;
        this->root = new_root;
    }
    this->D_aitti = 2 * this->root->center - 1;
}

void AITTI::build(const Relation &R) {
    if (R.empty())
        return;
    
    Timestamp maxEnd = 0;
    for (const auto& r : R)
        maxEnd = max(maxEnd, r.end);
    
    update_domain(maxEnd);
    
    for (const auto& r : R)
        insert(r);
}

void AITTI::insert(const Record &r) {
    update_domain(r.end);
    if (!this->root)
        return;

    auto update_mbr = [&](AITTINode* node) {
        node->minAttr = min(node->minAttr, r.secondAttr);
        node->maxAttr = max(node->maxAttr, r.secondAttr);
    };

    function<void(AITTINode*, Timestamp, Timestamp, unsigned)> insert_rec =
        [&](AITTINode* node, Timestamp lo, Timestamp hi, unsigned level) {
            if (!node)
                return;

            update_mbr(node);

            if (r.start <= node->center && node->center <= r.end) {
                node->insert(r);
                return;
            }
            
            auto mid_odd = [](Timestamp a, Timestamp b) -> Timestamp {
                Timestamp m = (a + b) / 2;
                return (m % 2 == 0) ? m + 1 : m;
            };
            
            if (r.end < node->center) {
                Timestamp nhi = node->center - 2;
                if (nhi < lo)
                    return;
                if (!node->left) {
                    Timestamp c = mid_odd(lo, nhi);
                    node->left = new AITTINode(c, level + 1);
                }
                insert_rec(node->left, lo, nhi, level + 1);
            } else {
                Timestamp nlo = node->center + 2;
                if (nlo > hi)
                    return;
                if (!node->right) {
                    Timestamp c = mid_odd(nlo, hi);
                    node->right = new AITTINode(c, level + 1);
                }
                insert_rec(node->right, nlo, hi, level + 1);
            }
        };

    insert_rec(this->root, 1, this->D_aitti, 0);
}

void AITTI::insert_hybrid(const Record &r) {
    if (!this->root)
        return;

    auto update_mbr = [&](AITTINode* node) {
        node->minAttr = min(node->minAttr, r.secondAttr);
        node->maxAttr = max(node->maxAttr, r.secondAttr);
    };

    function<void(AITTINode*, unsigned)> insert_rec =
        [&](AITTINode* node, unsigned level) {
            if (!node)
                return;

            update_mbr(node);

            if (r.start <= node->center && node->center <= r.end) {
                node->insert(r);
                return;
            }
            
            if (r.end < node->center) {
                if (!node->left) {
                    Timestamp newCenter = (r.start + r.end) / 2;
                    if (newCenter % 2 == 0) newCenter--;
                    if (newCenter < 1) newCenter = 1;
                    node->left = new AITTINode(newCenter, level + 1);
                }
                insert_rec(node->left, level + 1);
                return;
            }
            
            if (!node->right) {
                Timestamp newCenter = (r.start + r.end) / 2;
                if (newCenter % 2 == 0) newCenter--;
                node->right = new AITTINode(newCenter, level + 1);
            }
            insert_rec(node->right, level + 1);
        };

    insert_rec(this->root, 0);
}

void AITTI::query(RangeQuery Q, int lowerConstraint, int upperConstraint, vector<RecordId>& results) {
    stack<AITTINode*> S;
    AITTINode* curr;
    
    if (this->root->maxAttr >= lowerConstraint && this->root->minAttr <= upperConstraint)
        S.push(this->root);
    
    while (!S.empty()) {
        curr = S.top();
        S.pop();

        if (curr->bA.empty() && !curr->usesRish) {
            if (curr->left && curr->left->maxAttr >= lowerConstraint && curr->left->minAttr <= upperConstraint)
                S.push(curr->left);
            if (curr->right && curr->right->maxAttr >= lowerConstraint && curr->right->minAttr <= upperConstraint)
                S.push(curr->right);
            continue;
        }

        if (Q.start <= curr->center && curr->center <= Q.end) {
            if (curr->usesRish)
                curr->rish->query_case1(lowerConstraint, upperConstraint, results);
            else {
                auto it = lower_bound(curr->bA.begin(), curr->bA.end(), lowerConstraint, [](const RecordAttr& r, int val) { return r.secondAttr < val; });
                size_t idx = it - curr->bA.begin();
                for (; idx < curr->bA.size() && curr->bA[idx].secondAttr <= upperConstraint; ++idx)
                    results.push_back(curr->bA[idx].id);
            }
            
            if (curr->left && curr->left->maxAttr >= lowerConstraint && curr->left->minAttr <= upperConstraint)
                S.push(curr->left);
            if (curr->right && curr->right->maxAttr >= lowerConstraint && curr->right->minAttr <= upperConstraint)
                S.push(curr->right);
        }
        else if (Q.end < curr->center) {
            if (curr->usesRish)
                curr->rish->query_case2(lowerConstraint, upperConstraint, Q.end, results);
            else {
                auto it = lower_bound(curr->bA.begin(), curr->bA.end(), lowerConstraint, [](const RecordAttr& r, int val) { return r.secondAttr < val; });
                size_t idx = it - curr->bA.begin();
                for (; idx < curr->bA.size() && curr->bA[idx].secondAttr <= upperConstraint; ++idx) {
                    if ((*curr->starts)[idx] <= Q.end)
                        results.push_back(curr->bA[idx].id);
                }
            }
            
            if (curr->left && curr->left->maxAttr >= lowerConstraint && curr->left->minAttr <= upperConstraint)
                S.push(curr->left);
        }
        else if (Q.start > curr->center) {
            if (curr->usesRish)
                curr->rish->query_case3(lowerConstraint, upperConstraint, Q.start, results);
            else {
                auto it = lower_bound(curr->bA.begin(), curr->bA.end(), lowerConstraint, [](const RecordAttr& r, int val) { return r.secondAttr < val; });
                size_t idx = it - curr->bA.begin();
                for (; idx < curr->bA.size() && curr->bA[idx].secondAttr <= upperConstraint; ++idx) {
                    if ((*curr->ends)[idx] >= Q.start)
                        results.push_back(curr->bA[idx].id);
                }
            }
            
            if (curr->right && curr->right->maxAttr >= lowerConstraint && curr->right->minAttr <= upperConstraint)
                S.push(curr->right);
        }
    }
}

float AITTI::get_size_in_mb() {
    if (!this->root) return 0;
    size_t bytes = 0;
    stack<AITTINode*> S;
    
    S.push(this->root);
    while (!S.empty()) {
        AITTINode* curr = S.top();
        S.pop();
        
        bytes += sizeof(AITTINode);
        bytes += curr->bA.capacity() * sizeof(RecordAttr);
        
        if (curr->usesRish) {
            if (curr->rish)
                bytes += curr->rish->get_size_in_mb() * 1024 * 1024;
        } else if (!curr->bA.empty() && curr->starts) {
            bytes += curr->starts->capacity() * sizeof(Timestamp);
            bytes += curr->ends->capacity() * sizeof(Timestamp);
        }
        
        if (curr->left)
            S.push(curr->left);
        if (curr->right)
            S.push(curr->right);
    }
    
    return float(bytes) / (1024 * 1024);
}

int AITTI::get_height() {
    if (!this->root)
        return 0;
    
    int max_height = 0;
    stack<pair<AITTINode*, int>> S;
    S.push({this->root, 1});
    
    while (!S.empty()) {
        auto [curr, height] = S.top();
        S.pop();
        
        max_height = max(max_height, height);
        
        if (curr->left)
            S.push({curr->left, height + 1});
        if (curr->right)
            S.push({curr->right, height + 1});
    }
    
    return max_height;
}

AITTIStats AITTI::get_statistics() {
    AITTIStats stats = {};
    stats.min_node_size = SIZE_MAX;
    
    size_t total_records = 0;
    size_t rish_memory = 0;
    size_t vector_memory = 0;
    size_t node_overhead = 0;
    
    stack<AITTINode*> S;
    S.push(this->root);
    
    while (!S.empty()) {
        AITTINode* curr = S.top();
        S.pop();
        
        stats.total_nodes++;
        node_overhead += sizeof(AITTINode);
        
        if (!curr->left && !curr->right)
            stats.leaf_nodes++;
        else
            stats.internal_nodes++;
        
        size_t node_size = curr->size();
        if (node_size == 0) {
            stats.empty_nodes++;
        } else {
            total_records += node_size;
            stats.min_node_size = min(stats.min_node_size, node_size);
            stats.max_node_size = max(stats.max_node_size, node_size);
        }
        
        if (!curr->usesRish) {
            vector_memory += curr->bA.capacity() * sizeof(RecordAttr);
        }
        
        if (curr->usesRish) {
            stats.rish_nodes++;
            if (curr->rish)
                rish_memory += curr->rish->get_size_in_mb() * 1024 * 1024;
        } else {
            stats.vector_nodes++;
            if (curr->starts) {
                vector_memory += curr->starts->capacity() * sizeof(Timestamp);
                vector_memory += curr->ends->capacity() * sizeof(Timestamp);
            }
        }
        
        if (curr->left) S.push(curr->left);
        if (curr->right) S.push(curr->right);
    }
    
    stats.height = get_height();
    stats.total_records = total_records;
    stats.avg_node_size = (double)total_records / stats.total_nodes;
    stats.rish_memory_mb = (double)rish_memory / (1024*1024);
    stats.vector_memory_mb = (double)vector_memory / (1024*1024);
    stats.node_overhead_mb = (double)node_overhead / (1024*1024);
    stats.total_memory_mb = stats.rish_memory_mb + stats.vector_memory_mb + stats.node_overhead_mb;
    
    return stats;
}

void AITTI::print_statistics() {
    AITTIStats s = get_statistics();
    
    cout << "AITTI_BI Tree Structure (vectorThreshold=" << VECTORIZATION_THRESHOLD << ")" << endl;
    cout << "Height               : " << s.height << endl;
    cout << "Total nodes          : " << s.total_nodes << endl;
    cout << "Internal nodes       : " << s.internal_nodes << endl;
    cout << "Leaf nodes           : " << s.leaf_nodes << endl;
}
