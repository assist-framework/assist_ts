#pragma once

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <optional>
#include <assist/core/model/nodes/BaseNode.h>
#include <assist/core/ObjectFactory.h>

namespace assist::dsl {

//==============================================================
// Runtime values
//==============================================================

class Value {
public:
    virtual ~Value() = default;

    const std::type_info * getTypeInfo() { return &typeid(*this); }

    template<class T>
    bool is() const {
        return dynamic_cast<const T*>(this) != nullptr;
    }

    template<class T>
    T& as() {
        return dynamic_cast<T&>(*this);
    }

    template<class T>
    const T& as() const {
        return dynamic_cast<const T&>(*this);
    }
};

using ValuePtr = std::shared_ptr<Value>;

class BoolValue : public Value {
public:
    bool value = false;

    static ValuePtr make(const std::string & s) {
        BoolValue * value = new BoolValue();
        value->value = (s == "True");
        return ValuePtr(value);
    }
};

class NumberValue : public Value {
public:
    double value = 0.0;

    static ValuePtr make(const std::string & s) {
        NumberValue * value = new NumberValue();
        std::stringstream ss(s);
        ss>>value->value;
        return ValuePtr(value);
    }
};

class IdValue : public Value {
public:
    std::string value;

    static ValuePtr make(const std::string & s) {
        IdValue * value = new IdValue();
        value->value = s;
        return ValuePtr(value);
    }
};

class StringValue : public Value {
public:
    std::string value;

    static ValuePtr make(const std::string & s) {
        StringValue * value = new StringValue();

        if (s.size() >= 2 && s.front() == '\'' && s.back() == '\'')
            value->value = s.substr(1, s.size() - 2);
        else
            value->value = s;

        return ValuePtr(value);
    }
};

class RefValue : public Value {
public:
    std::string name;
    std::string val;

    static ValuePtr make(const std::string & s, const std::string & v) {
        RefValue * value = new RefValue();
        value->name = s;
        value->val = v;
        return ValuePtr(value);
    }
};

class NodeValue : public Value {
public:
    core::BaseNode::SPtr node;

    static ValuePtr make(core::BaseNode::SPtr node) {
        NodeValue * value = new NodeValue();
        value->node = node;
        return ValuePtr(value);
    }
};

class ListValue : public Value {
public:

    std::vector<ValuePtr> elements;

    static std::shared_ptr<ListValue> make() {
        ListValue * list = new ListValue();
        return std::shared_ptr<ListValue>(list);
    }

    inline void addElement(ValuePtr v) { elements.push_back(v); }
};

class TypeValue : public Value {
public:
    std::string classname;
    std::string templatename;

    static ValuePtr make(const std::string & s, const std::string & v = "") {
        TypeValue * value = new TypeValue();
        value->classname = s;
        value->templatename = v;
        return ValuePtr(value);
    }
};


//==============================================================
// Function execution
//==============================================================
class CallContext;

class Registry {
public:

    typedef std::function<ValuePtr(const CallContext&)> Function;

    static int registerFunction(const std::string& name,Function function);

    static Function* find(const std::string& name);

};

class Environment {
public:
    void set(const std::string& name,ValuePtr value) {
        variables[name] = std::move(value);
    }

    ValuePtr get(const std::string& name) const {
        auto it = variables.find(name);
        if(it == variables.end()) return nullptr;
        return it->second;
    }

private:

    std::unordered_map<std::string,ValuePtr> variables;
};

//==============================================================
// AST
//==============================================================

class ExecutionContext {
public:
    core::BaseNodeContext *nodeContext = nullptr;
    Environment environment;

    void define(const std::string& name,ValuePtr value) {
        environment.set(name,value);
    }

    ValuePtr resolve(const std::string & name) {
        return environment.get(name);
    }
};

class Argument {
public:
    virtual ~Argument() {}

    virtual ValuePtr eval(ExecutionContext& context) = 0;

};

using ArgumentPtr = std::shared_ptr<Argument>;

class RegularArgument;
class NamedArgument;

class CallContext {
public:
    ValuePtr arg(size_t i) const {
        if (i >= regular_arguments.size()) return nullptr;
        if (regular_values[i]) return regular_values[i];

        regular_values[i] = regular_arguments[i]->eval(context);
        return regular_values[i];
    }

    unsigned argSize() const { return regular_arguments.size(); }

    ValuePtr namedArg(const std::string& name) const {
        auto it = named_values.find(name);
        if (it != named_values.cend()) return it->second;

        auto it2 = named_arguments.find(name);
        if (it2 == named_arguments.cend()) {
            std::cerr << "[DSL] no argument named " << name << " are specified" << std::endl;
            return NULL;
        }

        auto res = it2->second->eval(context);
        named_values[name] = res;
        return res;
    }


    bool hasNamed(const std::string& name) const {
        return named_arguments.find(name) != named_arguments.cend();
    }

    CallContext(ExecutionContext & c,const std::vector<ArgumentPtr> & r,const std::unordered_map<std::string,ArgumentPtr> & n)
    : context(c)
    , regular_arguments(r)
    , named_arguments(n) {
        regular_values.resize(regular_arguments.size(),NULL);
    }

private:
    ExecutionContext & context;
    const std::vector<ArgumentPtr> & regular_arguments;
    const std::unordered_map<std::string,ArgumentPtr> & named_arguments;

    mutable std::vector<ValuePtr> regular_values;
    mutable std::unordered_map<std::string,ValuePtr> named_values;
};

class Expression {
public:
    std::optional<std::string> variable;

    virtual ValuePtr execute(ExecutionContext& context) = 0;
};

using ExpressionPtr = std::shared_ptr<Expression>;

class RegularArgument : public Argument {
public:
    std::string id;

    ValuePtr eval(ExecutionContext& context) override {
        auto res = context.resolve(id);
        if (! res) std::cerr << "[DSL] no variable " << id << " found in the environement" << std::endl;
        return res;
    }

};

class NamedArgument : public Argument {
public:
    ExpressionPtr expr;

    ValuePtr eval(ExecutionContext& context) override { return expr->execute(context); }

};

class TypeExpression : public Expression {
public:

    TypeValue type;

    virtual ~TypeExpression(){}

    static std::shared_ptr<TypeExpression> make() { return std::make_shared<TypeExpression>(); }

    ValuePtr execute(ExecutionContext& context) override {        
        core::BaseObjectDescription desc;
        desc.className = type.classname;
        desc.templateName = type.templatename;

        auto node = core::ObjectFactoryBase::create(&desc, context.nodeContext);
        if (! node) {
            std::cerr << "[DSL] cannot create component " << type.classname << "<" << type.templatename << "> ==> not found in the factory" << std::endl;
            return NULL;
        }
        context.nodeContext->moveNode(node);

        if (variable) {
            node->setName(*variable);
            context.define(*variable,NodeValue::make(node));
        }

        return NULL;
    }
};

class ValueExpression : public Expression {
public:

    ValuePtr value;

    virtual ~ValueExpression(){}

    static std::shared_ptr<ValueExpression> make() { return std::make_shared<ValueExpression>(); }

    ValuePtr execute(ExecutionContext& context) override {
        if(variable) context.define(*variable,value);
        return value;
    }
};



class CallExpression : public Expression {
public:
    std::string function;
    std::vector<ArgumentPtr> regular_arguments;
    std::unordered_map<std::string,ArgumentPtr> named_arguments;

    virtual ~CallExpression(){}

    static std::shared_ptr<CallExpression> make() { return std::make_shared<CallExpression>(); }

    ValuePtr execute(ExecutionContext& context) override {
        Registry::Function *fn = Registry::find(function);

        if(!fn) {
            std::cerr << "[DSL] function missing : " << function << std::endl;
            return nullptr;
        }

        CallContext call(context,regular_arguments,named_arguments);
        ValuePtr result = (*fn)(call);

        if(variable && result) {
            context.define(*variable,result);
        }

        return result;
    }

    void add_named_argument(const std::string & name,ExpressionPtr e) {
        auto arg = new NamedArgument();
        arg->expr = e;
        named_arguments[name] = ArgumentPtr(arg);
    }

    void add_regular_argument(const std::string & name) {
        auto arg = new RegularArgument();
        arg->id = name;
        regular_arguments.push_back(ArgumentPtr(arg));
    }
};

//==============================================================
// Program root
//==============================================================

class Program {
public:
    std::vector<ExpressionPtr> expressions;

    void execute(core::BaseNodeContext * c) {
        ExecutionContext context;
        context.nodeContext = c;

        std::cout << "[DSL] execute program\n";

        for(auto &expr : expressions) {
            expr->execute(context);
        }

        std::cout << "[DSL] program finished\n";
    }

    static Program & getProgram() {
        static Program s_program;
        return s_program;
    }

};



} // namespace assist::dsl
