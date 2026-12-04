#pragma once
#include <vector>
#include <algorithm>
using namespace std;

namespace TravelAgency {

    template <typename T>
    class Selection {
    private:
        vector<const T*> items;
    public:
        void add(const T* item) {
            if (item) items.push_back(item);
        }

        template <typename Predicate>
        void filter(Predicate pred) {
            items.erase(
                remove_if(items.begin(), items.end(),
                    [&](const T* ptr) { return !pred(ptr); }),
                items.end()
            );
        }

        const vector<const T*>& getItems() const { return items; }
        size_t size() const { return items.size(); }
    };

} // namespace TravelAgency