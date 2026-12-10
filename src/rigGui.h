#pragma once

#include "core/pack/IPack.h"
#include "GuiShell.h"

#include <memory>

namespace rigkit {

class RigKitEngine;

/**
 * @brief Toolkit-free GUI shell pack (`GuiShell` owner).
 * @details Apps may register `rigGui` explicitly or rely on `rigImGui` /
 *          `rigImTui` to bind a shared `GuiShell` for the engine. Because
 *          `GuiShell` outlives individual UI chrome fulfillments, swapping
 *          between `rigImGui` and `rigImTui` preserves commands, shortcuts,
 *          recent files, and active document context.
 */
class rigGui : public IPack {
  public:
	rigGui();
	bool init() override;
	/// Files the `rig.ui.*` `.rig` codecs on `MEcs::serializers()`.
	void setup() override;
	void update(float /*dt*/) override {}
	void draw() override {}
	void cleanup() override;

	gui::GuiShell& shell() { return *m_shell; }
	const gui::GuiShell& shell() const { return *m_shell; }
	std::shared_ptr<gui::GuiShell> shellPtr() const { return m_shell; }

	/// Return (creating if needed) the shared `GuiShell` bound to @p engine.
	static std::shared_ptr<gui::GuiShell> ensureForEngine(RigKitEngine& engine);
	/// Release any engine-keyed fallback `GuiShell` (called on pack teardown).
	static void releaseForEngine(RigKitEngine* engine);

  private:
	std::shared_ptr<gui::GuiShell> m_shell;
};

/**
 * @brief Obtain the shared toolkit-free `GuiShell` for @p engine.
 * @details Returns the explicit `rigGui` pack shell if registered, or creates
 *          and caches the engine-scoped shell so `rigImGui` / `rigImTui` and
 *          `*Ui` packs always share one instance.
 */
gui::GuiShell* guiShell(RigKitEngine& engine);

} // namespace rigkit
