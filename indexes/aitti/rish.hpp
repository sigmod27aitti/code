#pragma once
#include <vector>
#include <algorithm>
#include <limits>
#include <iostream>
#include "../aLIT/containers/relation.h"

using namespace std;

struct RishNode {
    vector<Timestamp> child_A_min;
    vector<Timestamp> child_A_max;
    vector<Timestamp> child_Tl_min;
    vector<Timestamp> child_Th_max;
    vector<RishNode*> children;
    
    vector<RecordId> ids;
    vector<Timestamp> A_vals;
    vector<Timestamp> Tl_vals;
    vector<Timestamp> Th_vals;
    
    Timestamp A_min = numeric_limits<Timestamp>::max();
    Timestamp A_max = numeric_limits<Timestamp>::min();
    Timestamp Tl_min = numeric_limits<Timestamp>::max();
    Timestamp Th_max = numeric_limits<Timestamp>::min();
    
    bool is_leaf() const { return children.empty(); }
};

class Rish {
public:
    RishNode* root;

    Rish(const Relation& records) : root(nullptr) { build(records); }
    Rish() : root(nullptr) {}
    
    ~Rish() {
        if (root) destroy(root);
    }
    
    void destroy(RishNode* n) {
        for (auto c : n->children) destroy(c);
        delete n;
    }

    void build(const Relation& records) {
        if (records.empty()) return;
        root = build_rec(records, 0, records.size());
    }

    RishNode* build_rec(const Relation& records, int l, int r) {
        RishNode* n = new RishNode();
        
        if (r - l <= (int)CAPACITY) {
            n->ids.reserve(r - l);
            n->A_vals.reserve(r - l);
            n->Tl_vals.reserve(r - l);
            n->Th_vals.reserve(r - l);
            
            for (int i = l; i < r; ++i) {
                n->ids.push_back(records[i].id);
                n->A_vals.push_back(records[i].start);
                n->Tl_vals.push_back(records[i].end);
                n->Th_vals.push_back(records[i].secondAttr);
                
                n->Tl_min = min(n->Tl_min, records[i].end);
                n->Th_max = max(n->Th_max, (Timestamp)records[i].secondAttr);
            }
            n->A_min = records[l].start;
            n->A_max = records[r-1].start;
            
            return n;
        }
        
        int num_points = r - l;
        size_t ideal_num_children = (num_points + CAPACITY - 1) / CAPACITY;         
        size_t num_children = min(ideal_num_children, (size_t)CAPACITY);    
        size_t points_per_child = num_points / num_children;
        size_t remainder = num_points % num_children;
        
        n->children.reserve(num_children);
        n->child_A_min.reserve(num_children);
        n->child_A_max.reserve(num_children);
        n->child_Tl_min.reserve(num_children);
        n->child_Th_max.reserve(num_children);

        int current_idx = l;
        for (size_t i = 0; i < num_children; ++i) {
            size_t child_size = points_per_child + (i < remainder ? 1 : 0);
            
            RishNode* child = build_rec(records, current_idx, current_idx + child_size);
            n->children.push_back(child);
            n->child_A_min.push_back(child->A_min);
            n->child_A_max.push_back(child->A_max);
            n->child_Tl_min.push_back(child->Tl_min);
            n->child_Th_max.push_back(child->Th_max);
            
            n->A_min = min(n->A_min, child->A_min);
            n->A_max = max(n->A_max, child->A_max);
            n->Tl_min = min(n->Tl_min, child->Tl_min);
            n->Th_max = max(n->Th_max, child->Th_max);
            
            current_idx += child_size;
        }
        
        return n;
    }

    void insert(const Record& r) {
        if (!root)
            root = new RishNode();

        RishNode* new_sibling = insert_rec(root, r);
        if (new_sibling) {
            RishNode* new_root = new RishNode();
            new_root->children.push_back(root);
            new_root->children.push_back(new_sibling);
            
            new_root->child_A_min.push_back(root->A_min);
            new_root->child_A_max.push_back(root->A_max);
            new_root->child_Tl_min.push_back(root->Tl_min);
            new_root->child_Th_max.push_back(root->Th_max);

            new_root->child_A_min.push_back(new_sibling->A_min);
            new_root->child_A_max.push_back(new_sibling->A_max);
            new_root->child_Tl_min.push_back(new_sibling->Tl_min);
            new_root->child_Th_max.push_back(new_sibling->Th_max);
            
            new_root->A_min = min(root->A_min, new_sibling->A_min);
            new_root->A_max = max(root->A_max, new_sibling->A_max);
            new_root->Tl_min = min(root->Tl_min, new_sibling->Tl_min);
            new_root->Th_max = max(root->Th_max, new_sibling->Th_max);
            
            root = new_root;
        }
    }

    RishNode* insert_rec(RishNode* n, const Record& r) {
        Timestamp A = r.start, Tl = r.end, Th = r.secondAttr;
        
        n->A_min = min(n->A_min, A);
        n->A_max = max(n->A_max, A);
        n->Tl_min = min(n->Tl_min, Tl);
        n->Th_max = max(n->Th_max, Th);
        
        if (n->children.empty()) {
            auto a_lo = lower_bound(n->A_vals.begin(), n->A_vals.end(), A);
            auto a_hi = upper_bound(a_lo, n->A_vals.end(), A);
            size_t a_start = a_lo - n->A_vals.begin();
            size_t a_end = a_hi - n->A_vals.begin();
            
            auto tl_lo = lower_bound(n->Tl_vals.begin() + a_start, n->Tl_vals.begin() + a_end, Tl);
            auto tl_hi = upper_bound(tl_lo, n->Tl_vals.begin() + a_end, Tl);
            size_t tl_start = tl_lo - n->Tl_vals.begin();
            size_t tl_end = tl_hi - n->Tl_vals.begin();
            
            auto id_pos = lower_bound(n->ids.begin() + tl_start, n->ids.begin() + tl_end, r.id);
            size_t idx = id_pos - n->ids.begin();
            
            n->ids.insert(id_pos, r.id);
            n->A_vals.insert(n->A_vals.begin() + idx, A);
            n->Tl_vals.insert(n->Tl_vals.begin() + idx, Tl);
            n->Th_vals.insert(n->Th_vals.begin() + idx, Th);
            
            if (n->ids.size() > CAPACITY)
                return split_leaf(n);
            return nullptr;
        }
        
        auto it = lower_bound(n->child_A_max.begin(), n->child_A_max.end(), A);
        size_t ci = (it == n->child_A_max.end()) ? n->children.size() - 1 : it - n->child_A_max.begin();
        
        RishNode* new_child = insert_rec(n->children[ci], r);
        
        n->child_A_min[ci] = n->children[ci]->A_min;
        n->child_A_max[ci] = n->children[ci]->A_max;
        n->child_Tl_min[ci] = n->children[ci]->Tl_min;
        n->child_Th_max[ci] = n->children[ci]->Th_max;
        
        if (new_child) {
            size_t ins = ci + 1;
            
            n->children.insert(n->children.begin() + ins, new_child);
            n->child_A_min.insert(n->child_A_min.begin() + ins, new_child->A_min);
            n->child_A_max.insert(n->child_A_max.begin() + ins, new_child->A_max);
            n->child_Tl_min.insert(n->child_Tl_min.begin() + ins, new_child->Tl_min);
            n->child_Th_max.insert(n->child_Th_max.begin() + ins, new_child->Th_max);
            
            if (n->children.size() > CAPACITY)
                return split_internal(n);
        }
        return nullptr;
    }
    
    RishNode* split_leaf(RishNode* n) {
        RishNode* sib = new RishNode();
        size_t mid = n->ids.size() / 2;
        
        sib->ids.assign(n->ids.begin() + mid, n->ids.end());
        sib->A_vals.assign(n->A_vals.begin() + mid, n->A_vals.end());
        sib->Tl_vals.assign(n->Tl_vals.begin() + mid, n->Tl_vals.end());
        sib->Th_vals.assign(n->Th_vals.begin() + mid, n->Th_vals.end());
        
        n->ids.resize(mid);
        n->A_vals.resize(mid);
        n->Tl_vals.resize(mid);
        n->Th_vals.resize(mid);
        
        n->A_min = n->A_vals.front();
        n->A_max = n->A_vals.back();
        n->Tl_min = *min_element(n->Tl_vals.begin(), n->Tl_vals.end());
        n->Th_max = *max_element(n->Th_vals.begin(), n->Th_vals.end());
        
        sib->A_min = sib->A_vals.front();
        sib->A_max = sib->A_vals.back();
        sib->Tl_min = *min_element(sib->Tl_vals.begin(), sib->Tl_vals.end());
        sib->Th_max = *max_element(sib->Th_vals.begin(), sib->Th_vals.end());
        
        return sib;
    }
    
    RishNode* split_internal(RishNode* n) {
        RishNode* sib = new RishNode();
        size_t mid = n->children.size() / 2;
        
        sib->children.assign(n->children.begin() + mid, n->children.end());
        sib->child_A_min.assign(n->child_A_min.begin() + mid, n->child_A_min.end());
        sib->child_A_max.assign(n->child_A_max.begin() + mid, n->child_A_max.end());
        sib->child_Tl_min.assign(n->child_Tl_min.begin() + mid, n->child_Tl_min.end());
        sib->child_Th_max.assign(n->child_Th_max.begin() + mid, n->child_Th_max.end());
        
        n->children.resize(mid);
        n->child_A_min.resize(mid);
        n->child_A_max.resize(mid);
        n->child_Tl_min.resize(mid);
        n->child_Th_max.resize(mid);
        
        n->A_min = n->child_A_min.front();
        n->A_max = n->child_A_max.back();
        n->Tl_min = *min_element(n->child_Tl_min.begin(), n->child_Tl_min.end());
        n->Th_max = *max_element(n->child_Th_max.begin(), n->child_Th_max.end());
        
        sib->A_min = sib->child_A_min.front();
        sib->A_max = sib->child_A_max.back();
        sib->Tl_min = *min_element(sib->child_Tl_min.begin(), sib->child_Tl_min.end());
        sib->Th_max = *max_element(sib->child_Th_max.begin(), sib->child_Th_max.end());
        
        return sib;
    }

    void remove(const Record& r) {
        remove_rec(root, r.id, r.start, r.end, r.secondAttr);
    }
    
    void remove_rec(RishNode* n, RecordId id, Timestamp A, Timestamp Tl, Timestamp Th) {
        if (n->Tl_min > Tl || n->Th_max < Th)
            return;
        
        if (n->children.empty()) {
            auto lo = lower_bound(n->A_vals.begin(), n->A_vals.end(), A);
            if (lo == n->A_vals.end() || *lo != A)
                return;
            auto hi = upper_bound(lo, n->A_vals.end(), A);
            size_t idx_start = lo - n->A_vals.begin();
            size_t idx_end = hi - n->A_vals.begin();
            
            auto tl_lo = lower_bound(n->Tl_vals.begin() + idx_start, n->Tl_vals.begin() + idx_end, Tl);
            if (tl_lo == n->Tl_vals.begin() + idx_end || *tl_lo != Tl)
                return;
            auto tl_hi = upper_bound(tl_lo, n->Tl_vals.begin() + idx_end, Tl);
            size_t tl_idx_start = tl_lo - n->Tl_vals.begin();
            size_t tl_idx_end = tl_hi - n->Tl_vals.begin();
            
            auto id_it = lower_bound(n->ids.begin() + tl_idx_start, n->ids.begin() + tl_idx_end, id);
            
            if (id_it != n->ids.begin() + tl_idx_end && *id_it == id) {
                size_t idx = id_it - n->ids.begin();
                n->ids.erase(n->ids.begin() + idx);
                n->A_vals.erase(n->A_vals.begin() + idx);
                n->Tl_vals.erase(n->Tl_vals.begin() + idx);
                n->Th_vals.erase(n->Th_vals.begin() + idx);
            }
            return;
        }
        
        auto it = lower_bound(n->child_A_max.begin(), n->child_A_max.end(), A);
        for (; it != n->child_A_max.end() && n->child_A_min[it - n->child_A_max.begin()] <= A; ++it) {
            size_t i = it - n->child_A_max.begin();
            if (n->child_Tl_min[i] > Tl || n->child_Th_max[i] < Th)
                continue;
            remove_rec(n->children[i], id, A, Tl, Th);
        }
    }

    void query_case1(Timestamp A_l, Timestamp A_h, vector<RecordId>& out) {
        if (root->A_min >= A_l && root->A_max <= A_h)
            query_case1_inside(root, out);
        else
            query_case1_rec(root, A_l, A_h, out);
    }

    void query_case1_inside(RishNode* n, vector<RecordId>& out) {
        if (n->is_leaf()) {
            out.insert(out.end(), n->ids.begin(), n->ids.end());
            return;
        }
        for (auto child : n->children)
            query_case1_inside(child, out);
    }

    void query_case1_rec(RishNode* n, Timestamp A_l, Timestamp A_h, vector<RecordId>& out) {
        if (n->is_leaf()) {
            auto lo = lower_bound(n->A_vals.begin(), n->A_vals.end(), A_l);
            auto hi = upper_bound(lo, n->A_vals.end(), A_h);
            for (auto it = lo; it != hi; ++it)
                out.push_back(n->ids[it - n->A_vals.begin()]);
            return;
        }

        auto low = lower_bound(n->child_A_max.begin(), n->child_A_max.end(), A_l);
        for (auto it = low; it != n->child_A_max.end() && n->child_A_min[it - n->child_A_max.begin()] <= A_h; ++it) {
            size_t i = it - n->child_A_max.begin();
            if (n->child_A_min[i] >= A_l && n->child_A_max[i] <= A_h)
                query_case1_inside(n->children[i], out);
            else
                query_case1_rec(n->children[i], A_l, A_h, out);
        }
    }

    void query_case2(Timestamp A_l, Timestamp A_h, Timestamp q_Th, vector<RecordId>& out) {
        if (root->Tl_min > q_Th) return;
        if (root->A_min >= A_l && root->A_max <= A_h)
            query_case2_inside(root, q_Th, out);
        else
            query_case2_rec(root, A_l, A_h, q_Th, out);
    }

    void query_case2_inside(RishNode* n, Timestamp q_Th, vector<RecordId>& out) {
        if (n->Tl_min > q_Th) return;
        if (n->is_leaf()) {
            for (size_t i = 0; i < n->ids.size(); ++i) {
                if (n->Tl_vals[i] <= q_Th)
                    out.push_back(n->ids[i]);
            }
            return;
        }
        for (size_t i = 0; i < n->children.size(); ++i) {
            if (n->child_Tl_min[i] <= q_Th)
                query_case2_inside(n->children[i], q_Th, out);
        }
    }

    void query_case2_rec(RishNode* n, Timestamp A_l, Timestamp A_h, Timestamp q_Th, vector<RecordId>& out) {
        if (n->Tl_min > q_Th) return;
        if (n->is_leaf()) {
            auto lo = lower_bound(n->A_vals.begin(), n->A_vals.end(), A_l);
            auto hi = upper_bound(lo, n->A_vals.end(), A_h);
            for (auto it = lo; it != hi; ++it) {
                size_t i = it - n->A_vals.begin();
                if (n->Tl_vals[i] <= q_Th)
                    out.push_back(n->ids[i]);
            }
            return;
        }

        auto low = lower_bound(n->child_A_max.begin(), n->child_A_max.end(), A_l);
        for (auto it = low; it != n->child_A_max.end() && n->child_A_min[it - n->child_A_max.begin()] <= A_h; ++it) {
            size_t i = it - n->child_A_max.begin();
            if (n->child_Tl_min[i] <= q_Th) {
                if (n->child_A_min[i] >= A_l && n->child_A_max[i] <= A_h)
                    query_case2_inside(n->children[i], q_Th, out);
                else
                    query_case2_rec(n->children[i], A_l, A_h, q_Th, out);
            }
        }
    }

    void query_case3(Timestamp A_l, Timestamp A_h, Timestamp q_Tl, vector<RecordId>& out) {
        if (root->Th_max < q_Tl) return;
        if (root->A_min >= A_l && root->A_max <= A_h)
            query_case3_inside(root, q_Tl, out);
        else
            query_case3_rec(root, A_l, A_h, q_Tl, out);
    }

    void query_case3_inside(RishNode* n, Timestamp q_Tl, vector<RecordId>& out) {
        if (n->Th_max < q_Tl) return;
        if (n->is_leaf()) {
            for (size_t i = 0; i < n->ids.size(); ++i) {
                if (n->Th_vals[i] >= q_Tl)
                    out.push_back(n->ids[i]);
            }
            return;
        }
        for (size_t i = 0; i < n->children.size(); ++i) {
            if (n->child_Th_max[i] >= q_Tl)
                query_case3_inside(n->children[i], q_Tl, out);
        }
    }

    void query_case3_rec(RishNode* n, Timestamp A_l, Timestamp A_h, Timestamp q_Tl, vector<RecordId>& out) {
        if (n->Th_max < q_Tl) return;
        if (n->is_leaf()) {
            auto lo = lower_bound(n->A_vals.begin(), n->A_vals.end(), A_l);
            auto hi = upper_bound(lo, n->A_vals.end(), A_h);
            for (auto it = lo; it != hi; ++it) {
                size_t i = it - n->A_vals.begin();
                if (n->Th_vals[i] >= q_Tl)
                    out.push_back(n->ids[i]);
            }
            return;
        }

        auto low = lower_bound(n->child_A_max.begin(), n->child_A_max.end(), A_l);
        for (auto it = low; it != n->child_A_max.end() && n->child_A_min[it - n->child_A_max.begin()] <= A_h; ++it) {
            size_t i = it - n->child_A_max.begin();
            if (n->child_Th_max[i] >= q_Tl) {
                if (n->child_A_min[i] >= A_l && n->child_A_max[i] <= A_h)
                    query_case3_inside(n->children[i], q_Tl, out);
                else
                    query_case3_rec(n->children[i], A_l, A_h, q_Tl, out);
            }
        }
    }

    float get_size_in_mb() {
        if (!root) return 0;
        size_t bytes = 0;
        vector<RishNode*> st;
        st.push_back(root);
        while (!st.empty()) {
            RishNode* n = st.back();
            st.pop_back();
            
            bytes += sizeof(RishNode);
            bytes += n->child_A_min.capacity() * sizeof(Timestamp);
            bytes += n->child_A_max.capacity() * sizeof(Timestamp);
            bytes += n->child_Tl_min.capacity() * sizeof(Timestamp);
            bytes += n->child_Th_max.capacity() * sizeof(Timestamp);
            bytes += n->children.capacity() * sizeof(RishNode*);
            bytes += n->ids.capacity() * sizeof(RecordId);
            bytes += n->A_vals.capacity() * sizeof(Timestamp);
            bytes += n->Tl_vals.capacity() * sizeof(Timestamp);
            bytes += n->Th_vals.capacity() * sizeof(Timestamp);
            
            for (auto c : n->children)
                st.push_back(c);
        }
        return float(bytes) / (1024 * 1024);
    }
};