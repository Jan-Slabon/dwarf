#ifndef CONDITIONAL_CALLBACK_HPP
#define CONDITIONAL_CALLBACK_HPP

#include <vector>
#include <string>

class GeoProxy;

class ConditionalCallback {
    public:
        virtual bool checkCondition(std::vector<std::string>) = 0;
        virtual void executeAction(GeoProxy&) = 0;
};
#endif // CONDITIONAL_CALLBACK_HPP