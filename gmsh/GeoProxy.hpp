#ifndef GEO_PROXY_HPP
#define GEO_PROXY_HPP

#include <vector>
#include "ConditionalCallback.hpp"
#include <memory>
#include "ElementsDB.hpp"

class GeoProxy {
public:
    class PostView {
    public:
        int viewTag;
        int step = 0;
        PostView(std::string name);

        void drawFieldAsDeformation(const std::vector<std::size_t>& nodeTags,
                                const std::vector<std::vector<double>>& displacements);
    };
    GeoProxy();
    ~GeoProxy();
    void addCallback(ConditionalCallback* callback);
    void startEventLoop();
    std::pair<std::vector<double>,std::vector<std::size_t>> getNodes() const;
    ElementsDB& getElements() const;
    PostView& addView(const std::string& name);
    void drawRectangle() const;

    private:
    inline static std::vector<PostView> views{};
    inline static std::vector<std::unique_ptr<ConditionalCallback>> callbacks{};
    inline static ElementsDB elementsDB{};
};
#endif // GEO_PROXY_HPP
