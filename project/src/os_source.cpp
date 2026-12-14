#include "os_source.h"

#include <print>
#include <stdexcept>

#include "os.h"
namespace nano_edr {
void OsSource::Trampoline(const os_event* ev, void* ctx) noexcept {
    IEventHandler* agent = static_cast<IEventHandler*>(ctx);
    try {
        if (ev != nullptr && ctx != nullptr) {
            EventParts parts;
            parts.ts = std::to_string(ev->ts);
            if (ev->pid == 0) {
                parts.pid = "";
            } else {
                parts.pid = std::to_string(ev->pid);
            }
            parts.type = ev->type ? ev->type : "";
            for (std::size_t i = 0; i < ev->field_count; i++) {
                parts.fields.push_back({ev->fields[i].key, ev->fields[i].value});
            }
            Event event(std::move(parts));
            agent->HandleEvent(event);
        }
    } catch (...) {
        agent->OnBroken();
        std::print(stderr, "ошибка обработки события\n");
    }
}
OsSource::OsSource(OsHandle handle)
    : handle_(std::move(handle)) {}
void OsSource::Run(IEventHandler* handler) {
    agent_ = handler;
    if (auto res = handle_.Subscribe(&OsSource::Trampoline, agent_); !res) {
        throw std::runtime_error(res.error().Message());
    }
    if (auto res = handle_.Start(); !res) {
        throw std::runtime_error(res.error().Message());
    }
    auto outcome = handle_.Wait(100);
    if (!outcome) {
        throw std::runtime_error(outcome.error().Message());
    }
    while (*outcome == WaitOutcome::kTimeout) {
        handler->OnTick();
        outcome = handle_.Wait(100);
        if (!outcome) {
            throw std::runtime_error(outcome.error().Message());
        }
    }
}
}  // namespace nano_edr