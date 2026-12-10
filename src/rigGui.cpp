#include "rigGui.h"

#include "core/RigKitEngine.h"
#include "core/pack/MPack.h"
#include "core/pack/PackRegistry.h"
#include "ecs/MEcs.h"
#include "UiSerializers.h"

#include <mutex>
#include <unordered_map>

namespace rigkit {
namespace {

std::mutex& shellMapMutex() {
	static std::mutex m;
	return m;
}

std::unordered_map<RigKitEngine*, std::shared_ptr<gui::GuiShell>>& shellMap() {
	static std::unordered_map<RigKitEngine*, std::shared_ptr<gui::GuiShell>> map;
	return map;
}

} // namespace

rigGui::rigGui() : IPack("rigGui"), m_shell(std::make_shared<gui::GuiShell>()) {}

bool rigGui::init() {
	auto* engine = getEngine();
	if (!engine) {
		return false;
	}
	std::lock_guard<std::mutex> lock(shellMapMutex());
	auto& slot = shellMap()[engine];
	if (slot) {
		// Another pack already requested the engine shell before rigGui::init() — adopt it so
		// everyone shares the exact same instance.
		m_shell = slot;
	} else {
		slot = m_shell;
	}
	return true;
}

void rigGui::setup() {
	auto* engine = getEngine();
	if (!engine) {
		return;
	}
	if (auto* ecsManager = engine->getECSManager()) {
		gui::registerUiSerializers(ecsManager->serializers());
	}
}

void rigGui::cleanup() {
	if (m_shell) {
		m_shell->reset();
	}
	releaseForEngine(getEngine());
}

std::shared_ptr<gui::GuiShell> rigGui::ensureForEngine(RigKitEngine& engine) {
	if (auto* packs = engine.getPackManager()) {
		if (auto pack = packs->getPack<rigGui>()) {
			std::lock_guard<std::mutex> lock(shellMapMutex());
			shellMap()[&engine] = pack->shellPtr();
			return pack->shellPtr();
		}
	}
	std::lock_guard<std::mutex> lock(shellMapMutex());
	auto& slot = shellMap()[&engine];
	if (!slot) {
		slot = std::make_shared<gui::GuiShell>();
	}
	return slot;
}

void rigGui::releaseForEngine(RigKitEngine* engine) {
	if (!engine) {
		return;
	}
	std::lock_guard<std::mutex> lock(shellMapMutex());
	shellMap().erase(engine);
}

gui::GuiShell* guiShell(RigKitEngine& engine) {
	return rigGui::ensureForEngine(engine).get();
}

} // namespace rigkit

namespace {
struct rigGuiRegistrar {
	rigGuiRegistrar() {
		rigkit::PackRegistry::instance().addFactory("rigGui", []() {
			return std::shared_ptr<rigkit::IPack>(std::make_shared<rigkit::rigGui>());
		});
	}
};
static rigGuiRegistrar rigGui_auto_reg;
} // namespace
