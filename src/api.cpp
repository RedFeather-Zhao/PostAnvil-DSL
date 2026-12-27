/**
 * @file   api.cpp
 * @brief  PostAnvil DSL 编译与执行接口的实现，不暴露 ANTLR 类型，适合跨动态库使用
 *
 * @author RedFeather-Zhao
 * @date   August 2026
 * @copyright Copyright (c) 2026 RedFeather-Zhao, All Rights Reserved.
 */
#include "postanvil/api.hpp"
#include "postanvil/compiler.hpp"

#include <memory>
#include <mutex>
#include <string>
#include <utility>

namespace postanvil {

// ========================= API Functions ==========================

const char* version() noexcept {
	return "0.9.0";
}

// ========================= API Classes ==========================

/**
 * @brief Program 类的内部实现
 */
struct Program::Impl {
	explicit Impl(CompiledProgram compiled_program)
		: program(std::move(compiled_program))
	{
	}

	CompiledProgram program;
};

/**
 * @brief Program 类的私有构造函数，接受一个唯一指针指向 Impl 实例
 *
 * @param impl - 指向 Impl 实例的唯一指针
 */
Program::Program(std::unique_ptr<Impl> impl) noexcept
	: m_impl(std::move(impl))
{
}

Program::Program(Program&&) noexcept = default;
Program& Program::operator=(Program&&) noexcept = default;
Program::~Program() = default;


Scene Program::evaluate(const Scene& scene) const
{
	if (!m_impl) {
		throw PARuntimeError("Cannot evaluate a moved-from program");
	}
	return m_impl->program.evaluate(scene);
}

struct Session::Impl {
	std::shared_ptr<const Program::Impl> program;
	std::string stream;
	std::mutex mutex;
	std::optional<std::uint64_t> last;
	std::uint64_t timestamp = 0;
	double width = 0, height = 0;
	StreamState state;
};

Session Program::session(std::string stream_id) const {
	if (!m_impl) throw PARuntimeError("Cannot use a moved-from program");
	auto impl = std::make_unique<Session::Impl>();
	impl->program = m_impl;
	impl->stream = std::move(stream_id);
	return Session(std::move(impl));
}

Session::Session(std::unique_ptr<Impl> impl) : m_impl(std::move(impl)) {}
Session::Session(Session&&) noexcept = default;
Session& Session::operator=(Session&&) noexcept = default;
Session::~Session() = default;

const std::string& Session::stream_id() const {
	if (!m_impl) throw PARuntimeError("Invalid session");
	return m_impl->stream;
}

void Session::reset() {
	if (!m_impl) throw PARuntimeError("Invalid session");
	std::scoped_lock lock(m_impl->mutex);
	m_impl->state = {};
	m_impl->last.reset();
	m_impl->timestamp = 0;
}

Scene Session::step(const Scene& scene, std::uint64_t frame_id, std::uint64_t timestamp_us) {
	if (!m_impl) throw PARuntimeError("Invalid session");
	auto& s = *m_impl;
	std::unique_lock lock(s.mutex, std::try_to_lock);
	if (!lock) throw PARuntimeError("Session is already processing a frame");
	if (s.last && (frame_id <= *s.last || timestamp_us < s.timestamp)) {
		throw PARuntimeError("Out of order frame or timestamp");
	}
	const auto& img = scene.img_info();
	if (s.last && (img.width != s.width || img.height != s.height)) {
		throw PARuntimeError("Reset Session before changing image dimensions");
	}
	auto next = s.state; // 快照只读共享，临时写入不会影响上一帧
	auto out = s.program->program.evaluate(scene, &s.state, &next, timestamp_us);
	s.state = std::move(next);
	s.width = img.width;
	s.height = img.height;
	s.last = frame_id;
	s.timestamp = timestamp_us;
	return out;
}

Program Compiler::compile(std::string_view source) const
{
	PostAnvilCompiler compiler;
	auto compiled = compiler.compile(source);
	return Program(std::make_unique<Program::Impl>(std::move(compiled)));
}

} // namespace postanvil
