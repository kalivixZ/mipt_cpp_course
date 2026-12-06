#include "rule.h"
#include <ranges>
#include <algorithm>

#include "rule_engine.h"
namespace nano_edr {
RuleBase::RuleBase(const std::string& id, Severity severity)
    : id_(id), severity_(severity) {};
void RuleBase::AddAction(const std::string& action) {
    actions_.push_back(action);
}
LambdaRule::LambdaRule(const std::string& id, Severity severity, Predicate predicate)
    : RuleBase(id, severity),
      predicate_(predicate) {}
bool LambdaRule::Check(const Event& event) {
    if (!predicate_ || !predicate_(event)) {
        return false;
    }
    CountHit();
    return true;
}
MatchRule::MatchRule(const std::string& id, Severity severity)
    : RuleBase(id, severity) {};

void MatchRule::AddCondition(std::unique_ptr<ICondition> condition) {
    conditions_.push_back(std::move(condition));
}

bool MatchRule::Check(const Event& event) {
    if (!std::ranges::all_of(conditions_, [&event](const auto& condition) { return condition->Matches(event); })) {
        return false;}
    CountHit();
    return true;
}

SequenceRule::SequenceRule(const std::string& id, Severity severity, uint64_t window_ms)
    : RuleBase(id, severity),
      window_ms_(window_ms) {}

void SequenceRule::SetFirst(std::unique_ptr<ICondition> condition) {
    first_ = std::move(condition);
}
void SequenceRule::SetSecond(std::unique_ptr<ICondition> condition) {
    second_ = std::move(condition);
}
bool SequenceRule::Check(const Event& event) {
    if (!first_ || !second_) {
        return false;
    }
    Timestamp event_ts_ms = event.ts();


    std::erase_if(pending_,[&event_ts_ms,this](const auto& el){
        return event_ts_ms.ms - el.ts_ms > window_ms_;});
    if (second_->Matches(event)) {
        auto found=std::ranges::find_if(pending_,[&event,this](auto& pending){
            return Linked(pending, event);});
        if (found!=pending_.end()){
            pending_.erase(found);
            CountHit();
            return true;
        }
    }
    if (first_->Matches(event)) {
        pending_.push_back({event_ts_ms.ms, event.pid()});
    }
    return false;
}
// Связаны ли шаги так, как требует правило.
bool SequenceRule::Linked(const Pending& first, const Event& second) const {
    if (child_of_prev_) {
        if (model_) {
            const auto* process = model_->FindProcess(second.pid());
            if (process && process->ppid == first.pid) {
                return true;
            } else {
                return false;
            }
        } else {
            return false;
        }
    } else if (same_pid_) {
        if (first.pid == second.pid()) {
            return true;
        } else {
            return false;
        }
    } else {
        return true;
    }
}
}  // namespace nano_edr