#include "Directory.h"

#include <iomanip>
#include <sstream>

//DO NOT MODIFY THIS START
Entry* Directory::clone() const
{
    return new Directory(*this);
}
//DO NOT MODIFY THIS END

//Implement constructor, destructor, member functions of the Directory class.
//...
Directory::Directory(const std::string& name)
    : name_(name), count_(0)
{
    for (size_t i = 0; i < maxcount_; ++i) {
        entries_[i] = 0;
    }
}

Directory::Directory(const Directory& o)
    : name_(o.name_), count_(o.count_)
{
    for (size_t i = 0; i < maxcount_; ++i) {
        entries_[i] = 0;
    }
    for (size_t i = 0; i < o.count_; ++i) {
        if (o.entries_[i]) {
            entries_[i] = o.entries_[i]->clone();
        }
    }
}

Directory::~Directory()
{
    for (size_t i = 0; i < count_; ++i) {
        delete entries_[i];
        entries_[i] = 0;
    }
}

const std::string& Directory::name() const
{
    return name_;
}

void Directory::print(std::ostream& os, size_t indent) const
{
    for (size_t i = 0; i < indent; ++i) {
        os << ' ';
    }
    os << "* " << name_ << '\n';

    for (size_t i = 0; i < count_; ++i) {
        Directory* dir = dynamic_cast<Directory*>(entries_[i]);
        size_t childIndent;
        if (dir) {
            childIndent = indent + print_indent_;
        } else {
            if (indent + print_indent_ == 0)
                childIndent = 0;
            else
                childIndent = indent + print_indent_ - 1;
        }
        entries_[i]->print(os, childIndent);
    }
}

std::string Directory::content() const
{
    std::ostringstream oss;
    for (size_t i = 0; i < count_; ++i) {
        oss << entries_[i]->name();
        if (i + 1 < count_) {
            oss << '\n';
        }
    }
    return oss.str();
}

size_t Directory::count() const
{
    return count_;
}

Entry* Directory::find(const std::string& name)
{
    for (size_t i = 0; i < count_; ++i) {
        if (entries_[i]->name() == name) {
            return entries_[i];
        }
    }
    return 0;
}

bool Directory::add(Entry* entry)
{
    if (!entry) return false;
    if (count_ >= maxcount_) return false;
    entries_[count_] = entry;
    ++count_;
    return true;
}

Entry* Directory::remove(const std::string& name)
{
    for (size_t i = 0; i < count_; ++i) {
        if (entries_[i]->name() == name) {
            Entry* e = entries_[i];
            for (size_t j = i + 1; j < count_; ++j) {
                entries_[j - 1] = entries_[j];
            }
            entries_[count_ - 1] = 0;
            --count_;
            return e;
        }
    }
    return 0;
}
