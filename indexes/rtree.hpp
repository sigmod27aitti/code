#include "def_global.h"
#include <boost/geometry.hpp>
#include <boost/geometry/index/rtree.hpp>
#include <boost/geometry/index/detail/rtree/utilities/statistics.hpp>

using namespace std;
namespace bg = boost::geometry;
namespace bgi = boost::geometry::index;

using Point3D = bg::model::point<int, 3, bg::cs::cartesian>;
using RTreeValue = pair<Point3D, RecordId>;
using Box3D = bg::model::box<Point3D>;

class RTree {
public:
    bgi::rtree<RTreeValue, bgi::rstar<CAPACITY>> rtree;

    RTree() {}

    RTree(const vector<RTreeValue>& values) : rtree(values.begin(), values.end()) {}

    void insert(const Record& rec) {
        Point3D point(rec.start, rec.end, rec.secondAttr);
        rtree.insert(make_pair(point, rec.id));
    }

    void remove(const Record& rec) {
        Point3D point(rec.start, rec.end, rec.secondAttr);
        rtree.remove(make_pair(point, rec.id));
    }

#ifdef WORKLOAD_VECTOR
    void query(const Box3D& query_box, vector<RTreeValue>& results) {
        rtree.query(bgi::intersects(query_box), back_inserter(results));
    }
#else
    void query(const Box3D& query_box, size_t& result) {
        for (auto it = rtree.qbegin(bgi::intersects(query_box)); it != rtree.qend(); ++it)
            result ^= it->second;
    }
#endif

    float memory_usage_mb() const {
        auto stats = bgi::detail::rtree::utilities::statistics(rtree);
        return (((get<1>(stats) + get<2>(stats)) * 4 * (sizeof(int) + sizeof(int))) + get<3>(stats) * sizeof(RTreeValue)) / float(1e6);
    }
    
    void print_statistics() const {
        auto stats = bgi::detail::rtree::utilities::statistics(rtree);
        cout << "R-tree Statistics" << endl;
        cout << "Levels               : " << get<0>(stats) << endl;
        cout << "Internal nodes       : " << get<1>(stats) << endl;
        cout << "Leaves               : " << get<2>(stats) << endl;
        cout << "Number of records    : " << get<3>(stats) << endl; 
        cout << "Min records per leaf : " << get<4>(stats) << endl;
        cout << "Max records per leaf : " << get<5>(stats) << endl;
    }
};
