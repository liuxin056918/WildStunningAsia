#ifndef FINDBYID_H
#define FINDBYID_H
#include <memory>
#include <string>
#include <vector>

template <typename T>
T* findById(const std::vector<std::unique_ptr<T>>& v, const std::string& id) {
    for (const auto& x : v) if (x->getId() == id) return x.get();
    return nullptr;
}
#endif
