#ifndef APOLO_EVAL_BOARDS_HPP
#define APOLO_EVAL_BOARDS_HPP
#include <cstdint>
#include <functional>
#include <vector>

namespace apolo {
struct EvalSample {
    bool ready{false};
    bool fault{true};
    std::int32_t voltage_mv{0};
    std::int32_t current_ma{0};
    std::uint32_t sequence{0};
};

class EvalCn0548Ardz {
public:
    using Read = std::function<bool(std::int32_t&, std::int32_t&)>;
    using SelfTest = std::function<bool()>;
    EvalSample acquire(const Read& read, const SelfTest& self_test,
                       bool data_ready, bool overrange) const {
        EvalSample s{};
        if (!self_test || !self_test() || overrange || !data_ready || !read)
            return s;
        if (!read(s.voltage_mv, s.current_ma)) return s;
        s.ready = true; s.fault = false;
        return s;
    }
};

class EvalAdicup3029 {
public:
    using UartWrite = std::function<bool(const std::vector<std::uint8_t>&)>;
    bool forward(const std::vector<std::uint8_t>& frame, const UartWrite& write) {
        if (frame.empty() || !write || !write(frame)) return false;
        ++sequence_;
        return true;
    }
    std::uint32_t sequence() const { return sequence_; }
private:
    std::uint32_t sequence_{0};
};
} // namespace apolo
#endif