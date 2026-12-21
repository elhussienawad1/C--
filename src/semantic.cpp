/*
 * C-- semantic analyzer and quadruple generator (see semantic.h)
 */
#include <algorithm>
#include <cstdio>
#include <sstream>
#include "semantic.h"

/* =================================================================== helpers */

static std::string quoteChar(int c) {
    switch (c) {
        case '\n': return "'\\n'";
        case '\t': return "'\\t'";
        case '\r': return "'\\r'";
        case '\0': return "'\\0'";
        case '\\': return "'\\\\'";
        case '\'': return "'\\''";
        default:   return std::string("'") + (char)c + "'";
    }
}

static std::string quoteString(const std::string& s) {
    std::string r = "\"";
    for (char c : s) {
        switch (c) {
            case '\n': r += "\\n";  break;
            case '\t': r += "\\t";  break;
            case '\r': r += "\\r";  break;
            case '"':  r += "\\\""; break;
            case '\\': r += "\\\\"; break;
            default:   r += c;
        }
    }
    return r + "\"";
}

static std::string floatText(double v) {
    std::ostringstream os;
    os << v;
    std::string s = os.str();
    if (s.find_first_of(".e") == std::string::npos) s += ".0";
    return s;
}

static bool isLiteralZero(Node* e) {
    return (e->k == NK::IntLit && e->ival == 0) || (e->k == NK::FloatLit && e->fval == 0.0);
}

/* =============================================================== diagnostics */

void Analyzer::error(int line, const std::string& msg) {
    diags.push_back({line, true, msg, seq++});
    errors++;
}

void Analyzer::warn(int line, const std::string& msg) {
    diags.push_back({line, false, msg, seq++});
    warnings++;
}

void Analyzer::printDiagnostics(FILE* f) const {
    std::vector<Diagnostic> d = diags;
    std::stable_sort(d.begin(), d.end(), [](const Diagnostic& x, const Diagnostic& y) {
        return x.line != y.line ? x.line < y.line : x.seq < y.seq;
    });
    for (const Diagnostic& x : d)
        fprintf(f, "Semantic %s at line %d: %s\n", x.isError ? "error" : "warning",
                x.line, x.msg.c_str());
}

/* ================================================================ quadruples */

void Analyzer::emit(const std::string& op, const std::string& a1,
                    const std::string& a2, const std::string& res) {
    out->push_back({op, a1, a2, res});
}

void Analyzer::printQuads(FILE* f, bool tsv) const {
    if (tsv) {
        for (const Quad& q : code)
            fprintf(f, "%s\t%s\t%s\t%s\n", q.op.c_str(), q.arg1.c_str(), q.arg2.c_str(),
                    q.result.c_str());
        return;
    }
    fprintf(f, "%-5s %-10s %-18s %-18s %s\n", "#", "OP", "ARG1", "ARG2", "RESULT");
    fprintf(f, "%s\n", std::string(70, '-').c_str());
    int i = 0;
    for (const Quad& q : code) {
        auto show = [](const std::string& s) { return s.empty() ? std::string("-") : s; };
        fprintf(f, "%-5d %-10s %-18s %-18s %s\n", ++i, q.op.c_str(), show(q.arg1).c_str(),
                show(q.arg2).c_str(), show(q.result).c_str());
    }
}

/* ===================================================================== types */

bool Analyzer::isPrimitive(const std::string& t) const {
    return t == "int" || t == "float" || t == "char" || t == "bool" || t == "string";
}

bool Analyzer::isNumeric(const std::string& t) const {
    return t == "int" || t == "float" || t == "char";
}

bool Analyzer::isClassType(const std::string& t) const {
    return st.lookupClass(t) != nullptr;
}

bool Analyzer::typeExists(const std::string& t) const {
    return isPrimitive(t) || t == "void" || isClassType(t);
}

/* implicit conversions allowed on assignment, argument passing and return */
bool Analyzer::canConvert(const std::string& from, const std::string& to) const {
    if (from == "error" || to == "error") return true;
    if (from == to) return true;
    if (from == "int"  && to == "float") return true;   /* ITOF        */
    if (from == "char" && to == "int")   return true;   /* CTOI        */
    if (from == "char" && to == "float") return true;   /* CTOI + ITOF */
    return false;
}

/* emit the type-conversion quadruples that turn v into type `to` */
std::string Analyzer::convert(const Operand& v, const std::string& to) {
    if (v.type == to || v.type == "error" || to == "error") return v.place;
    std::string p = v.place;
    std::string from = v.type;
    if (from == "char" && (to == "int" || to == "float")) {
        std::string t = newTemp();
        emit("CTOI", p, "", t);
        p = t; from = "int";
    }
    if (from == "int" && to == "float") {
        std::string t = newTemp();
        emit("ITOF", p, "", t);
        p = t;
    }
    return p;
}

std::string Analyzer::coerce(const Operand& v, const std::string& to, int line,
                             const std::string& what) {
    if (!canConvert(v.type, to)) {
        error(line, "type mismatch: cannot assign a value of type '" + v.type + "' to " +
                    what + " of type '" + to + "'");
        return v.place;
    }
    return convert(v, to);
}

/* ===================================================================== driver */

void Analyzer::run(Node* program) {
    if (!program) return;

    /* pass 1: class names */
    for (Node* d : program->list)
        if (d->k == NK::Class) declareClass(d);

    /* pass 2: class members */
    for (auto& cn : classNodes) declareMembers(cn.first, cn.second);

    /* pass 3: global function signatures */
    for (Node* d : program->list)
        if (d->k == NK::Func) {
            Symbol* f = declareFunction(d, nullptr, true);
            if (f) funcNodes.push_back({f, d});
        }

    /* pass 4: bodies and global variables, in source order */
    for (Node* d : program->list) {
        switch (d->k) {
            case NK::DeclGroup:
                out = &globalCode;
                declGroup(d);
                break;
            case NK::Func:
                for (auto& fn : funcNodes)
                    if (fn.second == d) genFunction(fn.first, d);
                break;
            case NK::Class:
                for (auto& cn : classNodes)
                    if (cn.second == d) genClass(cn.first, d);
                break;
            default:
                break;
        }
    }

    /* unused global variables / constants */
    closeScopeChecks(st.global());

    /* entry point */
    Symbol* mainSym = st.global()->find("main");
    if (!mainSym || mainSym->kind != SymKind::Function) {
        warn(program->list.empty() ? 1 : program->list.back()->line,
             "no 'main' function is defined");
    } else {
        mainSym->used = true;
        if (mainSym->type != "int")
            warn(mainSym->line, "'main' should return 'int'");
        if (!mainSym->paramTypes.empty())
            warn(mainSym->line, "'main' should not take parameters");
    }

    /* final layout: global initialization, call main, halt, then the code */
    code = globalCode;
    if (mainSym && mainSym->kind == SymKind::Function) {
        code.push_back({"CALL", "main", "0", ""});
    }
    code.push_back({"HALT", "", "", ""});
    code.insert(code.end(), funcCode.begin(), funcCode.end());
}

/* ==================================================================== classes */

void Analyzer::declareClass(Node* cls) {
    if (Symbol* prev = st.global()->find(cls->name)) {
        if (prev->kind == SymKind::Class)
            error(cls->line, "duplicate declaration of class '" + cls->name +
                             "' (first declared at line " + std::to_string(prev->line) + ")");
        else
            error(cls->line, "class name '" + cls->name + "' conflicts with " +
                             kindName(prev->kind) + " declared at line " +
                             std::to_string(prev->line));
        return;
    }
    Symbol* s = st.declareIn(st.global(), cls->name, SymKind::Class, cls->name, cls->line);
    s->initialized = true;
    classNodes.push_back({s, cls});
}

void Analyzer::declareMembers(Symbol* cls, Node* node) {
    st.enter(st.global());
    cls->members = st.open(ScopeKind::Class, cls->name, cls);

    bool isPublic = false;   /* members are private by default */
    for (Node* m : node->list) {
        if (m->k == NK::Access) {
            isPublic = m->isPublic;
        } else if (m->k == NK::DeclGroup) {
            for (Node* d : m->list) {
                std::string type = d->type;
                if (!typeExists(type)) {
                    error(d->line, "undeclared class '" + type + "' used as type of attribute '" +
                                   d->name + "'");
                    type = "error";
                } else if (type == cls->name) {
                    error(d->line, "class '" + cls->name +
                                   "' cannot contain an attribute of its own type ('" + d->name + "')");
                    type = "error";
                }
                if (Symbol* prev = cls->members->find(d->name)) {
                    error(d->line, "duplicate member '" + d->name + "' in class '" + cls->name +
                                   "' (first declared at line " + std::to_string(prev->line) + ")");
                    continue;
                }
                Symbol* f = st.declare(d->name, d->isConst ? SymKind::ConstField : SymKind::Field,
                                       type, d->line);
                f->isPublic    = isPublic;
                f->ownerClass  = cls->name;
                f->initialized = d->a != nullptr || isClassType(type);
                if (d->a) fieldInits.push_back({f, d->a});
            }
        } else if (m->k == NK::Func) {
            if (m->isCtor && m->name != cls->name) {
                error(m->line, "member '" + m->name + "' of class '" + cls->name +
                               "' has no return type (a constructor must be named '" +
                               cls->name + "')");
                continue;
            }
            Symbol* f = declareFunction(m, cls, isPublic);
            if (f) funcNodes.push_back({f, m});
        }
    }
    st.close();
}

/* declare a function, method or constructor and its parameter types */
Symbol* Analyzer::declareFunction(Node* f, Symbol* cls, bool isPublic) {
    Scope* scope = cls ? cls->members : st.global();
    SymKind kind = !cls ? SymKind::Function : f->isCtor ? SymKind::Constructor : SymKind::Method;

    if (Symbol* prev = scope->find(f->name)) {
        std::string what = kind == SymKind::Constructor ? "constructor for class '" + cls->name + "'"
                         : cls ? "member '" + f->name + "' in class '" + cls->name + "'"
                               : "'" + f->name + "'";
        error(f->line, "redeclaration of " + what + " (first declared at line " +
                       std::to_string(prev->line) + " as " + kindName(prev->kind) + ")");
        return nullptr;
    }
    std::string ret = f->type;
    if (!typeExists(ret)) {
        error(f->line, "undeclared class '" + ret + "' used as return type of '" + f->name + "'");
        ret = "error";
    }
    Symbol* s = st.declareIn(scope, f->name, kind, ret, f->line);
    s->isPublic = isPublic;
    if (cls) {
        s->ownerClass = cls->name;
        s->qname = cls->name + "." + f->name;
    }
    for (Node* p : f->list) {
        std::string t = p->type;
        if (!typeExists(t) || t == "void") {
            error(p->line, "undeclared class '" + t + "' used as type of parameter '" + p->name + "'");
            t = "error";
        }
        s->paramTypes.push_back(t);
        s->paramNames.push_back(p->name);
    }
    return s;
}

/* does creating an object of this class need to run code (field initializers,
   nested objects with initializers, or a zero-argument constructor)? */
bool Analyzer::needsInit(Symbol* cls, std::vector<Symbol*>& visiting) {
    if (!cls || !cls->members) return false;
    if (std::find(visiting.begin(), visiting.end(), cls) != visiting.end()) return false;
    visiting.push_back(cls);
    bool need = false;
    for (Symbol* m : cls->members->symbols) {
        if (m->kind != SymKind::Field && m->kind != SymKind::ConstField) continue;
        for (auto& fi : fieldInits)
            if (fi.first == m) need = true;
        if (Symbol* sub = st.lookupClass(m->type)) {
            std::vector<Symbol*> v2 = visiting;
            Symbol* ctor = sub->members ? sub->members->find(sub->name) : nullptr;
            if (needsInit(sub, v2) || (ctor && ctor->paramTypes.empty())) need = true;
        }
    }
    visiting.pop_back();
    return need;
}

/* emit the code that default-initializes the object at `place` */
void Analyzer::constructDefault(const std::string& place, Symbol* cls) {
    std::vector<Symbol*> v;
    if (needsInit(cls, v)) {
        emit("OBJPARAM", place);
        emit("CALL", cls->name + ".__init", "0");
    }
    Symbol* ctor = cls->members ? cls->members->find(cls->name) : nullptr;
    if (ctor && ctor->paramTypes.empty()) {
        ctor->used = true;
        emit("OBJPARAM", place);
        emit("CALL", ctor->qname, "0");
    }
}

/* generated method "<Class>.__init": runs the attribute initializers */
void Analyzer::genClassInit(Symbol* cls) {
    std::vector<Symbol*> v;
    if (!needsInit(cls, v)) return;

    emit("FUNC", cls->name + ".__init");
    st.enter(cls->members);
    for (Symbol* m : cls->members->symbols) {
        if (m->kind != SymKind::Field && m->kind != SymKind::ConstField) continue;
        Node* init = nullptr;
        for (auto& fi : fieldInits)
            if (fi.first == m) init = fi.second;
        if (init) {
            Operand val = expr(init);
            std::string p = coerce(val, m->type, init->line, "attribute '" + m->name + "'");
            emit("SETF", "this", m->name, p);
        } else if (Symbol* sub = st.lookupClass(m->type)) {
            std::vector<Symbol*> v2;
            Symbol* ctor = sub->members ? sub->members->find(sub->name) : nullptr;
            if (needsInit(sub, v2) || (ctor && ctor->paramTypes.empty())) {
                std::string t = newTemp();
                emit("GETF", "this", m->name, t);
                constructDefault(t, sub);
            }
        }
    }
    st.enter(st.global());
    emit("ENDFUNC", cls->name + ".__init");
}

void Analyzer::genClass(Symbol* cls, Node* node) {
    out = &funcCode;
    emit("CLASS", cls->name);
    genClassInit(cls);
    for (Node* m : node->list) {
        if (m->k != NK::Func) continue;
        for (auto& fn : funcNodes)
            if (fn.second == m) genFunction(fn.first, m);
    }
    emit("ENDCLASS", cls->name);
}

/* ================================================================== functions */

void Analyzer::genFunction(Symbol* fn, Node* node) {
    out = &funcCode;
    Symbol* cls = fn->ownerClass.empty() ? nullptr : st.lookupClass(fn->ownerClass);
    st.enter(cls ? cls->members : st.global());
    Scope* fs = st.open(ScopeKind::Function, fn->qname, fn);
    usedQNames.clear();
    loops.clear();

    emit("FUNC", fn->qname);
    for (size_t i = 0; i < fn->paramNames.size(); i++) {
        Node* pn = node->list[i];
        if (Symbol* prev = fs->find(pn->name)) {
            error(pn->line, "duplicate parameter '" + pn->name + "' in '" + fn->name +
                            "' (first declared at line " + std::to_string(prev->line) + ")");
            continue;
        }
        Symbol* p = st.declare(pn->name, SymKind::Parameter, fn->paramTypes[i], pn->line);
        p->initialized = true;
        p->qname = uniqueQName(pn->name);
        emit("PARAMDEF", fn->paramTypes[i], "", p->qname);
    }

    /* the body shares the function scope with the parameters, so
       "int f(int a) { int a; }" is a redeclaration */
    block(node->a, false);

    if (fn->type != "void" && fn->type != "error" && fn->kind != SymKind::Constructor &&
        !alwaysReturns(node->a))
        warn(node->line, std::string(fn->kind == SymKind::Method ? "method" : "function") + " '" +
                         fn->name + "' may reach its end without returning a value of type '" +
                         fn->type + "'");

    closeScopeChecks(fs);
    emit("ENDFUNC", fn->qname);
    st.enter(st.global());
}

bool Analyzer::alwaysReturns(Node* s) const {
    if (!s) return false;
    switch (s->k) {
        case NK::Return: return true;
        case NK::Block:
            for (Node* x : s->list)
                if (alwaysReturns(x)) return true;
            return false;
        case NK::If:     return s->c && alwaysReturns(s->b) && alwaysReturns(s->c);
        case NK::Repeat: return alwaysReturns(s->a);
        default:         return false;
    }
}

/* a quad name that is unique inside the current function, so that a
   variable in an inner block does not clash with an outer one or a global */
std::string Analyzer::uniqueQName(const std::string& name) {
    auto taken = [&](const std::string& n) {
        if (std::find(usedQNames.begin(), usedQNames.end(), n) != usedQNames.end()) return true;
        return st.global()->find(n) != nullptr;
    };
    std::string q = name;
    for (int i = 2; taken(q); i++) q = name + "_" + std::to_string(i);
    usedQNames.push_back(q);
    return q;
}

/* warnings for local symbols that were never read */
void Analyzer::closeScopeChecks(Scope* s) {
    for (Symbol* sym : s->symbols) {
        if (sym->used) continue;
        if (sym->kind == SymKind::Variable || sym->kind == SymKind::Object)
            warn(sym->line, std::string(sym->kind == SymKind::Object ? "object" : "variable") +
                            " '" + sym->name + "' is declared but never used");
        else if (sym->kind == SymKind::Constant)
            warn(sym->line, "constant '" + sym->name + "' is declared but never used");
    }
}

/* =============================================================== declarations */

void Analyzer::declGroup(Node* group) {
    for (Node* d : group->list) varDecl(d);
}

void Analyzer::varDecl(Node* d) {
    std::string type = d->type;
    Symbol* cls = st.lookupClass(type);
    if (!isPrimitive(type) && !cls) {
        error(d->line, "undeclared class '" + type + "' used in declaration of '" + d->name + "'");
        type = "error";
    }

    /* the initializer is evaluated before the name is in scope */
    Operand init;
    if (d->a) init = expr(d->a);
    std::vector<std::string> ctorArgs;
    Symbol* ctor = nullptr;
    if (d->hasArgs) {
        if (!cls) {
            if (type != "error")
                error(d->line, "'" + d->name + "' has type '" + type +
                               "', which is not a class, so it cannot take constructor arguments");
        } else {
            ctor = cls->members ? cls->members->find(cls->name) : nullptr;
            if (!ctor) {
                error(d->line, "class '" + cls->name + "' has no constructor, but object '" +
                               d->name + "' is given arguments");
            } else {
                ctor->used = true;
                if (!ctor->isPublic && st.currentClass() != cls)
                    error(d->line, "constructor of class '" + cls->name + "' is private");
                args(ctor, "constructor of class '" + cls->name + "'", d, ctorArgs);
            }
        }
    }

    if (Symbol* prev = st.lookupLocal(d->name)) {
        error(d->line, "redeclaration of '" + d->name + "' (first declared at line " +
                       std::to_string(prev->line) + " as " + kindName(prev->kind) + ")");
        return;
    }

    SymKind kind = d->isConst ? SymKind::Constant : cls ? SymKind::Object : SymKind::Variable;
    Symbol* s = st.declare(d->name, kind, type, d->line);
    bool isGlobal = st.current() == st.global();
    s->qname = isGlobal ? d->name : uniqueQName(d->name);
    if (cls) cls->used = true;

    if (d->a) {
        std::string what = std::string(d->isConst ? "constant" : "variable") + " '" + d->name + "'";
        std::string p = coerce(init, type, d->line, what);
        emit("ASSIGN", p, "", s->qname);
        s->initialized = true;
    } else if (cls) {
        emit("NEW", cls->name, "", s->qname);
        constructDefault(s->qname, cls);
        if (ctor && d->hasArgs) {
            emit("OBJPARAM", s->qname);
            for (auto& a : ctorArgs) emit("PARAM", a);
            emit("CALL", ctor->qname, std::to_string(ctorArgs.size()));
        }
        s->initialized = true;
    } else if (isGlobal) {
        /* globals are zero-initialized, as in C */
        s->initialized = true;
    }
}

/* ================================================================= statements */

void Analyzer::block(Node* b, bool newScope) {
    if (!b) return;
    Scope* sc = nullptr;
    if (newScope) sc = st.openBlock();
    for (Node* s : b->list) stmt(s);
    if (newScope) {
        closeScopeChecks(sc);
        st.close();
    }
}

std::string Analyzer::checkBool(const Operand& v, int line, const char* ctx) {
    if (v.type != "bool" && v.type != "error")
        error(line, std::string("condition of '") + ctx + "' must be of type 'bool', found '" +
                    v.type + "'");
    return v.place;
}

void Analyzer::stmt(Node* s) {
    if (!s) return;
    switch (s->k) {
    case NK::DeclGroup:
        declGroup(s);
        break;

    case NK::Block:
        block(s, true);
        break;

    case NK::ExprStmt:
        call(s->a, false);
        break;

    case NK::Assign: {
        const std::string& op = s->name;
        LValue lv = lvalue(s->a, true);
        if (op == "=") {
            Operand v = expr(s->b);
            if (!lv.ok) break;
            std::string p = coerce(v, lv.type, s->line, lv.desc);
            store(lv, p);
            if (lv.sym && !lv.isField) lv.sym->initialized = true;
            if (lv.sym && lv.isField) lv.sym->initialized = true;
            break;
        }
        /* compound assignment and ++ / -- read the old value first */
        Operand rhs;
        if (s->b) rhs = expr(s->b);
        else      rhs = {"1", "int"};
        if (!lv.ok) break;
        Operand cur = readLValue(lv);
        if (lv.sym && !lv.isField) markRead(lv.sym, s->line);

        std::string arith = (op == "+=" || op == "++") ? "ADD" : (op == "-=" || op == "--") ? "SUB"
                          : op == "*=" ? "MUL" : "DIV";
        if (op == "+=" && lv.type == "string") {
            if (rhs.type != "string" && rhs.type != "error") {
                error(s->line, "operator '+=' on a string needs a string, found '" + rhs.type + "'");
                break;
            }
            std::string t = newTemp();
            emit("CONCAT", cur.place, rhs.place, t);
            store(lv, t);
            break;
        }
        if (!isNumeric(lv.type) && lv.type != "error") {
            error(s->line, "operator '" + op + "' needs a numeric operand, but " + lv.desc +
                           " has type '" + lv.type + "'");
            break;
        }
        if (!isNumeric(rhs.type) && rhs.type != "error") {
            error(s->line, "operator '" + op + "' needs a numeric value, found '" + rhs.type + "'");
            break;
        }
        if (op == "/=" && isLiteralZero(s->b)) error(s->line, "division by zero");
        std::string rt = (lv.type == "float" || rhs.type == "float") ? "float" : "int";
        std::string a = convert(cur, rt), b = convert(rhs, rt);
        std::string t = newTemp();
        emit(arith, a, b, t);
        std::string p = coerce({t, rt}, lv.type, s->line, lv.desc);
        store(lv, p);
        break;
    }

    case NK::If: {
        Operand c = expr(s->a);
        std::string cp = checkBool(c, s->line, "if");
        std::string lElse = newLabel();
        emit("JF", cp, "", lElse);
        block(s->b, true);
        if (s->c) {
            std::string lEnd = newLabel();
            emit("JMP", "", "", lEnd);
            emit("LABEL", lElse);
            if (s->c->k == NK::If) stmt(s->c);
            else                   block(s->c, true);
            emit("LABEL", lEnd);
        } else {
            emit("LABEL", lElse);
        }
        break;
    }

    case NK::While: {
        std::string lStart = newLabel(), lEnd = newLabel();
        emit("LABEL", lStart);
        Operand c = expr(s->a);
        emit("JF", checkBool(c, s->line, "while"), "", lEnd);
        loops.push_back({lEnd, lStart});
        block(s->b, true);
        loops.pop_back();
        emit("JMP", "", "", lStart);
        emit("LABEL", lEnd);
        break;
    }

    case NK::Repeat: {
        std::string lStart = newLabel(), lCont = newLabel(), lEnd = newLabel();
        emit("LABEL", lStart);
        loops.push_back({lEnd, lCont});
        block(s->a, true);
        loops.pop_back();
        emit("LABEL", lCont);
        Operand c = expr(s->b);
        /* repeat ... until (c): loop again while c is false */
        emit("JF", checkBool(c, s->line, "until"), "", lStart);
        emit("LABEL", lEnd);
        break;
    }

    case NK::For: {
        Scope* sc = st.openBlock();   /* the init variable lives in the loop scope */
        if (s->a) stmt(s->a);
        std::string lCond = newLabel(), lCont = newLabel(), lEnd = newLabel();
        emit("LABEL", lCond);
        if (s->b) {
            Operand c = expr(s->b);
            emit("JF", checkBool(c, s->b->line, "for"), "", lEnd);
        }
        loops.push_back({lEnd, lCont});
        block(s->d, true);
        loops.pop_back();
        emit("LABEL", lCont);
        if (s->c) stmt(s->c);
        emit("JMP", "", "", lCond);
        emit("LABEL", lEnd);
        closeScopeChecks(sc);
        st.close();
        break;
    }

    case NK::Switch: {
        Operand v = expr(s->a);
        if (v.type != "int" && v.type != "char" && v.type != "error")
            error(s->line, "switch expression must be of type 'int' or 'char', found '" + v.type + "'");
        std::string lEnd = newLabel();
        std::vector<std::string> caseLabels;
        std::vector<long> seen;
        std::string lDefault;
        int defaultLine = 0;

        /* first the tests, then the case bodies in order (so fall-through works) */
        for (Node* c : s->list) {
            std::string l = newLabel();
            caseLabels.push_back(l);
            if (!c->a) {
                if (!lDefault.empty())
                    error(c->line, "multiple 'default' labels in one switch (first at line " +
                                   std::to_string(defaultLine) + ")");
                lDefault = l;
                defaultLine = c->line;
                continue;
            }
            std::string lt = c->a->k == NK::CharLit ? "char" : "int";
            if (v.type != "error" && lt != v.type)
                error(c->line, "case label of type '" + lt + "' does not match switch type '" +
                               v.type + "'");
            long key = c->a->ival;
            if (std::find(seen.begin(), seen.end(), key) != seen.end())
                error(c->line, "duplicate case label " +
                               (lt == "char" ? quoteChar(c->a->ival) : std::to_string(c->a->ival)));
            seen.push_back(key);
            std::string lit = lt == "char" ? quoteChar(c->a->ival) : std::to_string(c->a->ival);
            std::string t = newTemp();
            emit("EQ", v.place, lit, t);
            emit("JT", t, "", l);
        }
        emit("JMP", "", "", lDefault.empty() ? lEnd : lDefault);

        Scope* sc = st.openBlock();
        loops.push_back({lEnd, ""});
        for (size_t i = 0; i < s->list.size(); i++) {
            emit("LABEL", caseLabels[i]);
            for (Node* x : s->list[i]->list) stmt(x);
        }
        loops.pop_back();
        closeScopeChecks(sc);
        st.close();
        emit("LABEL", lEnd);
        break;
    }

    case NK::Break:
        if (loops.empty()) error(s->line, "'break' outside a loop or switch");
        else               emit("JMP", "", "", loops.back().breakLabel);
        break;

    case NK::Continue: {
        std::string target;
        for (auto it = loops.rbegin(); it != loops.rend(); ++it)
            if (!it->continueLabel.empty()) { target = it->continueLabel; break; }
        if (target.empty()) error(s->line, "'continue' outside a loop");
        else                emit("JMP", "", "", target);
        break;
    }

    case NK::Return: {
        Symbol* fn = st.currentFunction();
        std::string rt = fn ? fn->type : "void";
        bool isCtor = fn && fn->kind == SymKind::Constructor;
        if (s->a) {
            Operand v = expr(s->a);
            if (rt == "void") {
                error(s->line, std::string(isCtor ? "constructor" : "void function") + " '" +
                               (fn ? fn->name : "?") + "' cannot return a value");
                emit("RET");
            } else {
                std::string p = coerce(v, rt, s->line, "the return value of '" + fn->name + "'");
                emit("RET", p);
            }
        } else {
            if (rt != "void" && rt != "error")
                error(s->line, "'" + fn->name + "' must return a value of type '" + rt + "'");
            emit("RET");
        }
        break;
    }

    case NK::Print: {
        Operand v = expr(s->a);
        if (!isPrimitive(v.type) && v.type != "error")
            error(s->line, "cannot print a value of type '" + v.type + "'");
        emit("PRINT", v.place);
        break;
    }

    default:
        break;
    }
}

/* ================================================================ expressions */

void Analyzer::markRead(Symbol* s, int line) {
    s->used = true;
    bool local = s->scope != st.global() && s->scope->kind != ScopeKind::Class;
    if (local && !s->initialized && !s->warnedUninit &&
        (s->kind == SymKind::Variable || s->kind == SymKind::Constant)) {
        warn(line, "variable '" + s->name + "' is used before being initialized");
        s->warnedUninit = true;
    }
}

/* find a member of a class, checking it exists, is the right sort (attribute
   or method) and is accessible from the current code */
Symbol* Analyzer::member(Symbol* cls, const std::string& name, int line, bool wantMethod) {
    Symbol* m = cls->members ? cls->members->find(name) : nullptr;
    if (!m || (m->kind == SymKind::Constructor)) {
        error(line, std::string("class '") + cls->name + "' has no " +
                    (wantMethod ? "method" : "attribute") + " named '" + name + "'");
        return nullptr;
    }
    bool isMethod = m->kind == SymKind::Method;
    if (wantMethod && !isMethod) {
        error(line, "'" + name + "' is an attribute of class '" + cls->name +
                    "', not a method, so it cannot be called");
        return nullptr;
    }
    if (!wantMethod && isMethod) {
        error(line, "'" + name + "' is a method of class '" + cls->name +
                    "', not an attribute (missing '()'?)");
        return nullptr;
    }
    if (!m->isPublic && st.currentClass() != cls)
        error(line, std::string(isMethod ? "method" : "attribute") + " '" + name + "' of class '" +
                    cls->name + "' is private");
    m->used = true;
    return m;
}

Analyzer::LValue Analyzer::lvalue(Node* e, bool forWrite) {
    LValue lv;
    if (e->k == NK::Ident) {
        Symbol* s = st.lookup(e->name);
        if (!s) {
            error(e->line, "undeclared identifier '" + e->name + "'");
            return lv;
        }
        if (!s->isValue()) {
            error(e->line, "'" + e->name + "' is a " + kindName(s->kind) + ", not a variable");
            return lv;
        }
        lv.ok = true;
        lv.sym = s;
        lv.type = s->type;
        if (s->kind == SymKind::Field || s->kind == SymKind::ConstField) {
            /* bare attribute name inside a method: this.name */
            lv.isField = true;
            lv.base = "this";
            lv.field = s->name;
            lv.desc = "attribute '" + s->name + "'";
        } else {
            lv.base = s->qname;
            lv.desc = std::string(kindName(s->kind)) + " '" + s->name + "'";
        }
    } else if (e->k == NK::Member) {
        Operand obj = expr(e->a);           /* the object (marks it as used) */
        if (obj.type == "error") return lv;
        Symbol* cls = st.lookupClass(obj.type);
        if (!cls) {
            error(e->line, "cannot access attribute '" + e->name + "' of a value of type '" +
                           obj.type + "' (not an object)");
            return lv;
        }
        Symbol* m = member(cls, e->name, e->line, false);
        if (!m) return lv;
        lv.ok = true;
        lv.isField = true;
        lv.sym = m;
        lv.base = obj.place;
        lv.field = m->name;
        lv.type = m->type;
        lv.desc = "attribute '" + cls->name + "." + m->name + "'";
    }
    if (forWrite && lv.ok && lv.sym->isConst()) {
        error(e->line, "cannot assign to constant '" + lv.sym->name + "'");
        lv.ok = false;
    }
    return lv;
}

Analyzer::Operand Analyzer::readLValue(const LValue& lv) {
    if (!lv.ok) return {"?", "error"};
    if (!lv.isField) return {lv.base, lv.type};
    std::string t = newTemp();
    emit("GETF", lv.base, lv.field, t);
    return {t, lv.type};
}

void Analyzer::store(const LValue& lv, const std::string& value) {
    if (!lv.ok) return;
    if (lv.isField) emit("SETF", lv.base, lv.field, value);
    else            emit("ASSIGN", value, "", lv.base);
}

/* check the arguments of a call against the callee's parameters and return
   the (converted) argument places */
bool Analyzer::args(Symbol* callee, const std::string& what, Node* call,
                    std::vector<std::string>& places) {
    std::vector<Operand> vals;
    for (Node* a : call->list) vals.push_back(expr(a));
    if (vals.size() != callee->paramTypes.size()) {
        error(call->line, what + " expects " + std::to_string(callee->paramTypes.size()) +
                          " argument(s) but " + std::to_string(vals.size()) + " were given");
        for (auto& v : vals) places.push_back(v.place);
        return false;
    }
    bool ok = true;
    for (size_t i = 0; i < vals.size(); i++) {
        const std::string& want = callee->paramTypes[i];
        if (!canConvert(vals[i].type, want)) {
            error(call->line, "argument " + std::to_string(i + 1) + " of " + what +
                              ": cannot convert '" + vals[i].type + "' to '" + want +
                              "' (parameter '" + callee->paramNames[i] + "')");
            places.push_back(vals[i].place);
            ok = false;
        } else {
            places.push_back(convert(vals[i], want));
        }
    }
    return ok;
}

Analyzer::Operand Analyzer::call(Node* e, bool wantValue) {
    Symbol* fn = nullptr;
    std::string receiver;      /* object for a method call */
    std::string what;

    if (e->k == NK::Call) {
        Symbol* s = st.lookup(e->name);
        if (!s) {
            error(e->line, "call to undeclared function '" + e->name + "'");
            for (Node* a : e->list) expr(a);
            return {"?", "error"};
        }
        if (s->kind == SymKind::Function) {
            fn = s;
            what = "function '" + s->name + "'";
        } else if (s->kind == SymKind::Method) {
            fn = s;                    /* sibling method: called on this */
            receiver = "this";
            what = "method '" + s->ownerClass + "." + s->name + "'";
        } else if (s->kind == SymKind::Constructor || s->kind == SymKind::Class) {
            error(e->line, "a constructor cannot be called directly; declare an object instead");
            for (Node* a : e->list) expr(a);
            return {"?", "error"};
        } else {
            error(e->line, "'" + e->name + "' is a " + kindName(s->kind) + ", not a function");
            for (Node* a : e->list) expr(a);
            return {"?", "error"};
        }
    } else {   /* MethodCall */
        Operand obj = expr(e->a);
        if (obj.type == "error") {
            for (Node* a : e->list) expr(a);
            return {"?", "error"};
        }
        Symbol* cls = st.lookupClass(obj.type);
        if (!cls) {
            error(e->line, "cannot call method '" + e->name + "' on a value of type '" +
                           obj.type + "' (not an object)");
            for (Node* a : e->list) expr(a);
            return {"?", "error"};
        }
        fn = member(cls, e->name, e->line, true);
        if (!fn) {
            for (Node* a : e->list) expr(a);
            return {"?", "error"};
        }
        receiver = obj.place;
        what = "method '" + cls->name + "." + fn->name + "'";
    }

    fn->used = true;
    std::vector<std::string> places;
    args(fn, what, e, places);

    if (!receiver.empty()) emit("OBJPARAM", receiver);
    for (auto& p : places) emit("PARAM", p);

    std::string result;
    if (fn->type != "void") result = newTemp();
    emit("CALL", fn->qname, std::to_string(places.size()), result);

    if (wantValue && fn->type == "void") {
        error(e->line, what + " returns void, so its result cannot be used as a value");
        return {"?", "error"};
    }
    return {result, fn->type};
}

Analyzer::Operand Analyzer::expr(Node* e) {
    switch (e->k) {
    case NK::IntLit:   return {std::to_string(e->ival), "int"};
    case NK::FloatLit: return {floatText(e->fval), "float"};
    case NK::CharLit:  return {quoteChar(e->ival), "char"};
    case NK::StrLit:   return {quoteString(e->sval), "string"};
    case NK::BoolLit:  return {e->ival ? "true" : "false", "bool"};

    case NK::Ident:
    case NK::Member: {
        LValue lv = lvalue(e, false);
        if (!lv.ok) return {"?", "error"};
        if (e->k == NK::Ident) markRead(lv.sym, e->line);
        return readLValue(lv);
    }

    case NK::Call:
    case NK::MethodCall:
        return call(e, true);

    case NK::Unary: {
        Operand v = expr(e->a);
        if (v.type == "error") return v;
        std::string t = newTemp();
        if (e->name == "-") {
            if (!isNumeric(v.type)) {
                error(e->line, "unary '-' needs a numeric operand, found '" + v.type + "'");
                return {"?", "error"};
            }
            std::string rt = v.type == "float" ? "float" : "int";
            emit("NEG", convert(v, rt), "", t);
            return {t, rt};
        }
        if (v.type != "bool") {
            error(e->line, "operator '!' needs a 'bool' operand, found '" + v.type + "'");
            return {"?", "error"};
        }
        emit("NOT", v.place, "", t);
        return {t, "bool"};
    }

    case NK::Binary: {
        Operand l = expr(e->a), r = expr(e->b);
        const std::string& op = e->name;
        if (l.type == "error" || r.type == "error") return {"?", "error"};
        auto bad = [&]() -> Operand {
            error(e->line, "invalid operand types for '" + op + "': '" + l.type + "' and '" +
                           r.type + "'");
            return {"?", "error"};
        };

        /* logical */
        if (op == "&&" || op == "||") {
            if (l.type != "bool" || r.type != "bool") return bad();
            std::string t = newTemp();
            emit(op == "&&" ? "AND" : "OR", l.place, r.place, t);
            return {t, "bool"};
        }

        /* string concatenation */
        if (op == "+" && l.type == "string" && r.type == "string") {
            std::string t = newTemp();
            emit("CONCAT", l.place, r.place, t);
            return {t, "string"};
        }

        /* equality: numbers, or two values of the same primitive type */
        if (op == "==" || op == "!=") {
            std::string ct;
            if (isNumeric(l.type) && isNumeric(r.type))
                ct = (l.type == "float" || r.type == "float") ? "float"
                   : (l.type == "char" && r.type == "char") ? "char" : "int";
            else if (l.type == r.type && isPrimitive(l.type))
                ct = l.type;
            else if (l.type == r.type)
                return error(e->line, "objects of class '" + l.type + "' cannot be compared"),
                       Operand{"?", "error"};
            else
                return bad();
            std::string a = convert(l, ct), b = convert(r, ct);
            std::string t = newTemp();
            emit(op == "==" ? "EQ" : "NE", a, b, t);
            return {t, "bool"};
        }

        if (!isNumeric(l.type) || !isNumeric(r.type)) return bad();

        /* relational */
        if (op == "<" || op == ">" || op == "<=" || op == ">=") {
            std::string ct = (l.type == "float" || r.type == "float") ? "float"
                           : (l.type == "char" && r.type == "char") ? "char" : "int";
            std::string a = convert(l, ct), b = convert(r, ct);
            std::string t = newTemp();
            const char* q = op == "<" ? "LT" : op == ">" ? "GT" : op == "<=" ? "LE" : "GE";
            emit(q, a, b, t);
            return {t, "bool"};
        }

        /* arithmetic */
        if (op == "%" && (l.type == "float" || r.type == "float")) return bad();
        if ((op == "/" || op == "%") && isLiteralZero(e->b)) error(e->line, "division by zero");
        std::string rt = (l.type == "float" || r.type == "float") ? "float" : "int";
        std::string a = convert(l, rt), b = convert(r, rt);
        std::string t = newTemp();
        const char* q = op == "+" ? "ADD" : op == "-" ? "SUB" : op == "*" ? "MUL"
                      : op == "/" ? "DIV" : "MOD";
        emit(q, a, b, t);
        return {t, rt};
    }

    default:
        return {"?", "error"};
    }
}
