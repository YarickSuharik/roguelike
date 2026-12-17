#pragma once
#include <algorithm>
#include <concepts>
#include <cstddef>
#include <memory>
#include <span>
#include <utility>
#include <vector>
#include "base_controller.hpp"

namespace rl {

    template <std::derived_from<BaseController> T>
    class ControllerList {
    private:
        std::vector<std::unique_ptr<T>> m_controllers;

    public:
        void add(std::unique_ptr<T> controller);
        std::size_t size() const;
        const T* at(std::size_t index) const;
        std::span<const std::unique_ptr<T>> items() const;

        template <typename U>
        std::size_t countOf() const;
    };

    template <std::derived_from<BaseController> T>
    void ControllerList<T>::add(std::unique_ptr<T> controller) {
        if (controller) {
            m_controllers.push_back(std::move(controller));
        }
    }

    template <std::derived_from<BaseController> T>
    std::size_t ControllerList<T>::size() const {
        return m_controllers.size();
    }

    template <std::derived_from<BaseController> T>
    const T* ControllerList<T>::at(std::size_t index) const {
        return index < m_controllers.size() ? m_controllers[index].get() : nullptr;
    }

    template <std::derived_from<BaseController> T>
    std::span<const std::unique_ptr<T>> ControllerList<T>::items() const {
        return m_controllers;
    }

    // U задаётся явно при вызове, например list.countOf<AIController>()
    template <std::derived_from<BaseController> T>
    template <typename U>
    std::size_t ControllerList<T>::countOf() const {
        return std::count_if(m_controllers.begin(), m_controllers.end(),
            [](const std::unique_ptr<T>& controller) {
                return dynamic_cast<const U*>(controller.get()) != nullptr;
            });
    }

}