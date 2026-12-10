#include "UiSerializers.h"

#include "ecs/AddSerializer.h"
#include "ecs/EntityIdRemap.h"
#include "CUiPanel.h"

#include <cstdint>
#include <string>
#include <unordered_map>
#include <vector>

namespace rigkit {
namespace gui {
namespace {

using project::entityIdFromString;
using project::EntityIdMap;
using project::entityIdString;
using project::ordered_json;

/// Symbolic Contract document ids staged by deserialize until every entity
/// exists. Lives on the registry context so two documents never share it.
struct PendingUiRefs {
	struct GroupRefs {
		std::string panel;
		std::string parent;
	};
	struct ControlRefs {
		std::string panel;
		std::string group;
		std::string target;
	};
	struct ActionRefs {
		std::string panel;
		std::string group;
	};
	std::unordered_map<entt::entity, GroupRefs> groups;
	std::unordered_map<entt::entity, ControlRefs> controls;
	std::unordered_map<entt::entity, ActionRefs> actions;
};

PendingUiRefs& pendingUiRefs(entt::registry& reg) {
	return reg.ctx().emplace<PendingUiRefs>();
}

void readUiEntityRef(const ordered_json& j, const char* key, uint32_t& numericOut,
					 std::string& pendingOut) {
	if (!j.contains(key) || !j[key].is_string()) {
		return;
	}
	const auto id = j[key].get<std::string>();
	if (id.empty()) {
		return;
	}
	const entt::entity parsed = entityIdFromString(id);
	if (parsed != entt::null) {
		numericOut = static_cast<uint32_t>(parsed);
	} else {
		pendingOut = id;
	}
}

template <typename T>
T readUiToken(const ordered_json& j, const char* key, T fallback,
			  T (*fromToken)(const std::string&)) {
	if (!j.contains(key) || !j[key].is_string()) {
		return fallback;
	}
	return fromToken(j[key].get<std::string>());
}

bool serializeUiPanel(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CUiPanel>(e)) {
		return false;
	}
	const auto& p = reg.get<ecs::CUiPanel>(e);
	if (!p.role.empty()) {
		j["role"] = p.role;
	}
	if (p.surface != ecs::CUiPanel::Surface::Tool) {
		j["surface"] = ecs::uiSurfaceToken(p.surface);
	}
	j["order"] = p.order;
	j["visible"] = p.visible;
	j["preferredWidth"] = p.preferredWidth;
	j["preferredHeight"] = p.preferredHeight;
	return true;
}

bool deserializeUiPanel(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CUiPanel p;
	p.role = j.value("role", p.role);
	p.surface = readUiToken(j, "surface", p.surface, ecs::uiSurfaceFromToken);
	p.order = j.value("order", p.order);
	p.visible = j.value("visible", p.visible);
	p.preferredWidth = j.value("preferredWidth", p.preferredWidth);
	p.preferredHeight = j.value("preferredHeight", p.preferredHeight);
	reg.emplace_or_replace<ecs::CUiPanel>(e, std::move(p));
	return true;
}

bool serializeUiGroup(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CUiGroup>(e)) {
		return false;
	}
	const auto& g = reg.get<ecs::CUiGroup>(e);
	if (g.panel != 0) {
		j["panel"] = entityIdString(static_cast<entt::entity>(g.panel));
	}
	if (g.parent != 0) {
		j["parent"] = entityIdString(static_cast<entt::entity>(g.parent));
	}
	j["order"] = g.order;
	if (g.orientation != ecs::CUiGroup::Orientation::Vertical) {
		j["orientation"] = ecs::uiOrientToken(g.orientation);
	}
	if (g.collapsed) {
		j["collapsed"] = true;
	}
	return true;
}

bool deserializeUiGroup(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CUiGroup g;
	PendingUiRefs::GroupRefs pending;
	readUiEntityRef(j, "panel", g.panel, pending.panel);
	readUiEntityRef(j, "parent", g.parent, pending.parent);
	if (!pending.panel.empty() || !pending.parent.empty()) {
		pendingUiRefs(reg).groups[e] = std::move(pending);
	}
	g.order = j.value("order", g.order);
	g.orientation = readUiToken(j, "orientation", g.orientation, ecs::uiOrientFromToken);
	g.collapsed = j.value("collapsed", g.collapsed);
	reg.emplace_or_replace<ecs::CUiGroup>(e, std::move(g));
	return true;
}

bool serializeUiControl(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CUiControl>(e)) {
		return false;
	}
	const auto& c = reg.get<ecs::CUiControl>(e);
	j["panel"] = entityIdString(static_cast<entt::entity>(c.panel));
	if (c.group != 0) {
		j["group"] = entityIdString(static_cast<entt::entity>(c.group));
	}
	j["order"] = c.order;
	j["target"] = entityIdString(static_cast<entt::entity>(c.target));
	j["propertyKey"] = c.propertyKey;
	j["type"] = c.type;
	j["enabled"] = c.enabled;
	j["readOnly"] = c.readOnly;
	if (c.widget != ecs::CUiControl::Widget::Auto) {
		j["widget"] = ecs::uiWidgetToken(c.widget);
	}
	if (c.min != 0.f) {
		j["min"] = c.min;
	}
	if (c.max != 1.f) {
		j["max"] = c.max;
	}
	if (c.step != 0.01f) {
		j["step"] = c.step;
	}
	if (!c.options.empty()) {
		j["options"] = c.options;
	}
	return true;
}

bool deserializeUiControl(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CUiControl c;
	PendingUiRefs::ControlRefs pending;
	readUiEntityRef(j, "panel", c.panel, pending.panel);
	readUiEntityRef(j, "group", c.group, pending.group);
	readUiEntityRef(j, "target", c.target, pending.target);
	if (!pending.panel.empty() || !pending.group.empty() || !pending.target.empty()) {
		pendingUiRefs(reg).controls[e] = std::move(pending);
	}
	c.order = j.value("order", c.order);
	c.propertyKey = j.value("propertyKey", c.propertyKey);
	c.type = j.value("type", c.type);
	c.enabled = j.value("enabled", c.enabled);
	c.readOnly = j.value("readOnly", c.readOnly);
	c.widget = readUiToken(j, "widget", c.widget, ecs::uiWidgetFromToken);
	c.min = j.value("min", c.min);
	c.max = j.value("max", c.max);
	c.step = j.value("step", c.step);
	if (j.contains("options") && j["options"].is_array()) {
		for (const auto& opt : j["options"]) {
			if (opt.is_string()) {
				c.options.push_back(opt.get<std::string>());
			}
		}
	}
	reg.emplace_or_replace<ecs::CUiControl>(e, std::move(c));
	return true;
}

bool serializeUiAction(entt::registry& reg, entt::entity e, ordered_json& j) {
	if (!reg.all_of<ecs::CUiAction>(e)) {
		return false;
	}
	const auto& a = reg.get<ecs::CUiAction>(e);
	j["panel"] = entityIdString(static_cast<entt::entity>(a.panel));
	if (a.group != 0) {
		j["group"] = entityIdString(static_cast<entt::entity>(a.group));
	}
	j["order"] = a.order;
	j["actionId"] = a.actionId;
	j["enabled"] = a.enabled;
	return true;
}

bool deserializeUiAction(entt::registry& reg, entt::entity e, const ordered_json& j) {
	ecs::CUiAction a;
	PendingUiRefs::ActionRefs pending;
	readUiEntityRef(j, "panel", a.panel, pending.panel);
	readUiEntityRef(j, "group", a.group, pending.group);
	if (!pending.panel.empty() || !pending.group.empty()) {
		pendingUiRefs(reg).actions[e] = std::move(pending);
	}
	a.order = j.value("order", a.order);
	a.actionId = j.value("actionId", a.actionId);
	a.enabled = j.value("enabled", a.enabled);
	reg.emplace_or_replace<ecs::CUiAction>(e, std::move(a));
	return true;
}

void remapUiRefs(entt::registry& reg, const EntityIdMap& idMap) {
	auto remap = [&](uint32_t& id) {
		if (id == 0) {
			return;
		}
		const auto it = idMap.find(id);
		id = (it != idMap.end()) ? static_cast<uint32_t>(it->second) : 0;
	};
	for (auto e : reg.view<ecs::CUiGroup>()) {
		auto& g = reg.get<ecs::CUiGroup>(e);
		remap(g.panel);
		remap(g.parent);
	}
	for (auto e : reg.view<ecs::CUiControl>()) {
		auto& c = reg.get<ecs::CUiControl>(e);
		remap(c.panel);
		remap(c.group);
		remap(c.target);
	}
	for (auto e : reg.view<ecs::CUiAction>()) {
		auto& a = reg.get<ecs::CUiAction>(e);
		remap(a.panel);
		remap(a.group);
	}
}

void resolveUiRefs(entt::registry& reg,
				   const std::unordered_map<std::string, entt::entity>& entityByDocumentId) {
	auto resolve = [&](const std::string& id, uint32_t& dst) {
		if (id.empty()) {
			return;
		}
		const auto found = entityByDocumentId.find(id);
		dst = (found != entityByDocumentId.end())
				  ? static_cast<uint32_t>(entt::to_integral(found->second))
				  : 0;
	};
	auto& pending = pendingUiRefs(reg);
	for (auto it = pending.groups.begin(); it != pending.groups.end();) {
		if (reg.valid(it->first) && reg.all_of<ecs::CUiGroup>(it->first)) {
			auto& g = reg.get<ecs::CUiGroup>(it->first);
			resolve(it->second.panel, g.panel);
			resolve(it->second.parent, g.parent);
		}
		it = pending.groups.erase(it);
	}
	for (auto it = pending.controls.begin(); it != pending.controls.end();) {
		if (reg.valid(it->first) && reg.all_of<ecs::CUiControl>(it->first)) {
			auto& c = reg.get<ecs::CUiControl>(it->first);
			resolve(it->second.panel, c.panel);
			resolve(it->second.group, c.group);
			resolve(it->second.target, c.target);
		}
		it = pending.controls.erase(it);
	}
	for (auto it = pending.actions.begin(); it != pending.actions.end();) {
		if (reg.valid(it->first) && reg.all_of<ecs::CUiAction>(it->first)) {
			auto& a = reg.get<ecs::CUiAction>(it->first);
			resolve(it->second.panel, a.panel);
			resolve(it->second.group, a.group);
		}
		it = pending.actions.erase(it);
	}
}

void clearPendingUiRefs(entt::registry& reg) {
	auto& pending = pendingUiRefs(reg);
	pending.groups.clear();
	pending.controls.clear();
	pending.actions.clear();
}

} // namespace

void registerUiSerializers(project::ComponentSerializerRegistry& registry) {
	using project::addSerializer;

	addSerializer<ecs::CUiPanel>(registry, "UiPanel", "rig.ui.panel", serializeUiPanel,
								 deserializeUiPanel);
	addSerializer<ecs::CUiGroup>(registry, "UiGroup", "rig.ui.group", serializeUiGroup,
								 deserializeUiGroup, remapUiRefs, {}, resolveUiRefs,
								 clearPendingUiRefs);
	addSerializer<ecs::CUiControl>(registry, "UiControl", "rig.ui.control", serializeUiControl,
								   deserializeUiControl);
	addSerializer<ecs::CUiAction>(registry, "UiAction", "rig.ui.action", serializeUiAction,
								  deserializeUiAction);
}

} // namespace gui
} // namespace rigkit
