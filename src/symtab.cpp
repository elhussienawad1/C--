/*
 * C-- symbol table implementation
 */
#include <cstdio>
#include <functional>
#include "symtab.h"

const char* kindName(SymKind k) {
    switch (k) {
        case SymKind::Variable:    return "variable";
        case SymKind::Constant:    return "constant";
        case SymKind::Parameter:   return "parameter";
        case SymKind::Object:      return "object";
        case SymKind::Function:    return "function";
        case SymKind::Class:       return "class";
        case SymKind::Field:       return "field";
        case SymKind::ConstField:  return "const field";
        case SymKind::Method:      return "method";
        case SymKind::Constructor: return "constructor";
    }
    return "?";
}

SymbolTable::SymbolTable() {
    global_ = new Scope();
    global_->name  = "global";
    global_->kind  = ScopeKind::Global;
    global_->level = 0;
    current_ = global_;
}

Scope* SymbolTable::open(ScopeKind kind, const std::string& name, Symbol* owner) {
    Scope* s  = new Scope();
    s->name   = name;
    s->kind   = kind;
    s->parent = current_;
    s->level  = current_->level + 1;
    s->owner  = owner;
    current_->children.push_back(s);
    current_ = s;
    return s;
}

Scope* SymbolTable::openBlock() {
    std::string n = current_->name + ".block" + std::to_string(++current_->blockCount);
    return open(ScopeKind::Block, n);
}

Symbol* SymbolTable::declareIn(Scope* s, const std::string& name, SymKind kind,
                               const std::string& type, int line) {
    if (s->find(name)) return nullptr;
    Symbol* sym = new Symbol();
    sym->name  = name;
    sym->kind  = kind;
    sym->type  = type;
    sym->scope = s;
    sym->line  = line;
    sym->qname = name;
    s->symbols.push_back(sym);
    s->byName[name] = sym;
    order_.push_back(sym);
    return sym;
}

Symbol* SymbolTable::declare(const std::string& name, SymKind kind,
                             const std::string& type, int line) {
    return declareIn(current_, name, kind, type, line);
}

Symbol* SymbolTable::lookup(const std::string& name) const {
    for (Scope* s = current_; s; s = s->parent)
        if (Symbol* sym = s->find(name)) return sym;
    return nullptr;
}

Symbol* SymbolTable::lookupClass(const std::string& name) const {
    Symbol* s = global_->find(name);
    return (s && s->kind == SymKind::Class) ? s : nullptr;
}

Symbol* SymbolTable::currentFunction() const {
    for (Scope* s = current_; s; s = s->parent)
        if (s->kind == ScopeKind::Function) return s->owner;
    return nullptr;
}

Symbol* SymbolTable::currentClass() const {
    for (Scope* s = current_; s; s = s->parent)
        if (s->kind == ScopeKind::Class) return s->owner;
    return nullptr;
}

std::vector<Symbol*> SymbolTable::all() const { return order_; }

/* ---------------------------------------------------------------- printing */

static std::string details(const Symbol* s) {
    std::string d;
    auto paramList = [&]() {
        std::string p = "(";
        for (size_t i = 0; i < s->paramTypes.size(); i++) {
            if (i) p += ", ";
            p += s->paramTypes[i] + " " + s->paramNames[i];
        }
        return p + ")";
    };
    switch (s->kind) {
        case SymKind::Function:
            d = "params " + paramList() + " returns " + s->type;
            break;
        case SymKind::Method:
            d = std::string(s->isPublic ? "public" : "private") + ", params " + paramList() +
                " returns " + s->type;
            break;
        case SymKind::Constructor:
            d = std::string(s->isPublic ? "public" : "private") + ", params " + paramList();
            break;
        case SymKind::Field:
        case SymKind::ConstField:
            d = s->isPublic ? "public" : "private";
            break;
        case SymKind::Class: {
            int nf = 0, nm = 0;
            for (Symbol* m : s->members->symbols) {
                if (m->kind == SymKind::Field || m->kind == SymKind::ConstField) nf++;
                else nm++;
            }
            d = std::to_string(nf) + " field(s), " + std::to_string(nm) + " method(s)/ctor(s)";
            break;
        }
        default:
            break;
    }
    if (s->qname != s->name && s->ownerClass.empty()) d += (d.empty() ? "" : ", ") + std::string("quad name ") + s->qname;
    return d;
}

void SymbolTable::print(FILE* out, bool tsv) const {
    const char* fmt = "%-4s %-14s %-12s %-9s %-24s %-5s %-5s %-5s %-5s %s\n";
    if (!tsv) {
        fprintf(out, fmt, "#", "NAME", "KIND", "TYPE", "SCOPE", "LEVEL", "LINE", "INIT", "USED", "DETAILS");
        fprintf(out, "%s\n", std::string(112, '-').c_str());
    }

    int n = 0;
    std::function<void(const Scope*)> walk = [&](const Scope* sc) {
        for (const Symbol* s : sc->symbols) {
            bool valueLike = s->isValue();
            fprintf(out, tsv ? "%d\t%s\t%s\t%s\t%s\t%d\t%d\t%s\t%s\t%s\n"
                             : "%-4d %-14s %-12s %-9s %-24s %-5d %-5d %-5s %-5s %s\n",
                    ++n, s->name.c_str(), kindName(s->kind), s->type.c_str(),
                    sc->name.c_str(), sc->level, s->line,
                    valueLike ? (s->initialized ? "yes" : "no") : "-",
                    s->used ? "yes" : "no",
                    details(s).c_str());
        }
        for (const Scope* c : sc->children) walk(c);
    };
    walk(global_);
}
