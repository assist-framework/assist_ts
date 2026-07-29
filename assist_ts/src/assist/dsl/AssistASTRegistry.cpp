#include <assist/dsl/AssistASTRegistry.h>
#include <unordered_map>
#include <string>


namespace assist::dsl {

std::unordered_map<std::string,Registry::Function> registry_functions;

int Registry::registerFunction(const std::string& name,Function function) {
    registry_functions.emplace(std::move(name), function);
    return registry_functions.size();
}

Registry::Function* Registry::find(const std::string& name) {
    auto it = registry_functions.find(name);
    if(it == registry_functions.end()) return nullptr;
    return &it->second;
}

int FindClosestDistanceRegistry = Registry::registerFunction("FindClosestDistance",[](const CallContext& c) -> ValuePtr {
    std::cout << "CALLING FindClosestDistance !!!! arg=" << c.argSize() << std::endl;
    for (unsigned i=0;i<c.argSize();i++) {
//        std::cout << c.arg(i) << std::endl;
        std::cout << *(c.arg(i)->getTypeInfo()) << std::endl;
    }

    std::cout << c.namedArg("filter")->as<ListValue>().elements.size() << std::endl;

    return NULL;
});

}
