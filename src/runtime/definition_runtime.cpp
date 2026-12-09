// SPDX-FileCopyrightText: 2025-2026 Evgenij Cjura and project contributors
// SPDX-License-Identifier: Apache-2.0
#include "zhc/runtime/definition_runtime.hpp"

#include <cstring>

namespace zhc {

namespace {

bool has_exact_model(const PreparedDefinition& def, const char* wanted) {
    if (!def.zigbee_models) return false;
    for (std::uint8_t i = 0; i < def.zigbee_models_count; ++i) {
        const char* zm = def.zigbee_models[i];
        if (zm && std::strcmp(zm, wanted) == 0) return true;
    }
    return false;
}

// ASCII case-insensitive variant: z2m matches zigbeeModel case-insensitively
// (SNZB-03 units report "ms01" for "MS01"). Only consulted after every
// exact-case pass, so a differently-cased sibling ("DIMMER" / "Dimmer")
// keeps its own definition.
bool has_model_ci(const PreparedDefinition& def, const char* wanted) {
    if (!def.zigbee_models) return false;
    for (std::uint8_t i = 0; i < def.zigbee_models_count; ++i) {
        const char* zm = def.zigbee_models[i];
        if (!zm) continue;
        std::size_t k = 0;
        auto lo = [](char c) { return (c >= 'A' && c <= 'Z') ? char(c + 32) : c; };
        while (zm[k] && lo(zm[k]) == lo(wanted[k])) ++k;
        if (!zm[k] && !wanted[k]) return true;
    }
    return false;
}

// Substring candidates must be long enough to mean something. The registry
// carries ~110 zigbeeModels of four characters or fewer ("CCT", "RGB",
// "RGBW", "2PM", "H1", ...). As substrings they match a large share of
// unrelated modelIDs -- "CCT" alone appears in most colour-temperature
// lighting ids -- and because the substring pass runs before the generic
// fallback, a hit there also pre-empts synth_definition. The exact-match
// passes still serve those short definitions. (Review 2026-09, EZ-02.)
constexpr std::size_t kMinSubstrModelLen = 5;

// U+FFFD in UTF-8: a model string that was mangled upstream. It must never
// act as a substring candidate.
bool has_replacement_char(const char* s) {
    return std::strstr(s, "\xEF\xBF\xBD") != nullptr;
}

// Longest substring match against any of def's zigbeeModels. Returns
// 0 when no entry is a substring match.
std::size_t longest_substr_score(const PreparedDefinition& def,
                                  const char* wanted) {
    if (!def.zigbee_models || !wanted) return 0;
    std::size_t best = 0;
    for (std::uint8_t i = 0; i < def.zigbee_models_count; ++i) {
        const char* zm = def.zigbee_models[i];
        if (!zm) continue;
        const std::size_t len = std::strlen(zm);
        if (len < kMinSubstrModelLen) continue;
        if (has_replacement_char(zm)) continue;
        if (std::strstr(wanted, zm) == nullptr) continue;  // zm must appear in wanted
        if (len > best) best = len;
    }
    return best;
}

}  // namespace

const PreparedDefinition* find_definition_by_model(
    const char* model_id,
    std::span<const PreparedDefinition* const> registry) {
    if (!model_id || !*model_id) return nullptr;

    // Pass 1: exact match.
    for (const auto* def : registry) {
        if (!def) continue;
        if (has_exact_model(*def, model_id)) return def;
    }
    for (const auto* def : registry) {   // Pass 1c: case-insensitive exact
        if (def && has_model_ci(*def, model_id)) return def;
    }

    // Pass 2: longest substring. `wanted` contains `zm` — covers z2m's
    // tolerance for devices reporting e.g. "lumi.sensor_switch.aq3"
    // when the registry only lists "lumi.sensor_switch".
    const PreparedDefinition* best_def = nullptr;
    std::size_t best_score = 0;
    for (const auto* def : registry) {
        if (!def) continue;
        const std::size_t score = longest_substr_score(*def, model_id);
        if (score > best_score) {
            best_score = score;
            best_def   = def;
        }
    }
    return best_def;
}

namespace {

bool has_manufacturer_match(const PreparedDefinition& def,
                             const char* manu) {
    // No Tuya-style discriminator → candidate doesn't care about manu.
    if (!def.manufacturer_name_prefix &&
        (!def.manufacturer_names || def.manufacturer_names_count == 0)) {
        return true;
    }
    if (!manu) return false;

    if (def.manufacturer_names && def.manufacturer_names_count > 0) {
        for (std::uint8_t i = 0; i < def.manufacturer_names_count; ++i) {
            const char* m = def.manufacturer_names[i];
            if (m && std::strcmp(m, manu) == 0) return true;
        }
        // When an exact list is present, a miss disqualifies the
        // candidate — don't fall through to prefix.
        return false;
    }
    if (def.manufacturer_name_prefix) {
        const std::size_t plen = std::strlen(def.manufacturer_name_prefix);
        if (std::strncmp(def.manufacturer_name_prefix, manu, plen) == 0) {
            return true;
        }
    }
    return false;
}

// `list` (n ids) and `dev` hold the same clusters: same size, each id found.
bool same_clusters(const std::uint16_t* list, std::uint8_t n, std::span<const std::uint16_t> dev) {
    if (dev.size() != n) return false;
    for (std::uint8_t i = 0; i < n; ++i) {
        bool found = false;
        for (const std::uint16_t c : dev) found = found || c == list[i];
        if (!found) return false;
    }
    return true;
}

// z2m isFingerprintMatch's `endpoints` part: the device has exactly the layout's endpoint ids, each with the
// layout's profile, device id and (when given) cluster lists. Lists compare as sets (z2m: arrays in order; the
// descriptors list them ascending, as z2m's fingerprints do). z2m's `type: "Router"` is not checked. A layout with an
// `app_version` also needs the device's applicationVersion to be that one (-1 = unknown never is); one without
// endpoints checks only that.
bool layout_fits(const EndpointLayout& l, std::span<const DeviceEndpoint> eps, int app_version) {
    if (l.app_version >= 0 && app_version != l.app_version) return false;
    if (!l.endpoints) return true;
    if (eps.empty() || eps.size() != l.count) return false;
    for (std::uint8_t i = 0; i < l.count; ++i) {
        const EndpointFingerprint& f = l.endpoints[i];
        const DeviceEndpoint* d = nullptr;
        for (const DeviceEndpoint& e : eps)
            if (e.id == f.id) d = &e;
        if (!d || d->profile_id != f.profile_id || d->device_id != f.device_id) return false;
        if (f.in_clusters && !same_clusters(f.in_clusters, f.in_count, d->in_clusters)) return false;
        if (f.out_clusters && !same_clusters(f.out_clusters, f.out_count, d->out_clusters)) return false;
    }
    return true;
}

// A row for `model` whose manufacturer is `manu` (or any, for a layout row).
bool row_names(const FingerprintPair& fp, const char* model, const char* manu) {
    if (!fp.model || std::strcmp(fp.model, model) != 0) return false;
    if (!fp.manufacturer) return fp.layout != nullptr;
    return manu && std::strcmp(fp.manufacturer, manu) == 0;
}

// Pass 0: an exact (modelID, manufacturerName) fingerprint pair; a pair with a layout only when the device's
// endpoints fit it.
bool has_fingerprint_pair(const PreparedDefinition& def, const char* model,
                          const char* manu, std::span<const DeviceEndpoint> eps, int app_version) {
    if (!def.fingerprints) return false;
    for (std::uint8_t i = 0; i < def.fingerprints_count; ++i) {
        const FingerprintPair& fp = def.fingerprints[i];
        if (row_names(fp, model, manu) && (!fp.layout || layout_fits(*fp.layout, eps, app_version))) return true;
    }
    return false;
}

// With the endpoints known, a def whose layout rows name this device (and missed, or Pass 0 would have taken
// it) takes it in no later pass: z2m moves on to another definition.
bool vetoed(const PreparedDefinition& def, const char* model, const char* manu,
            std::span<const DeviceEndpoint> eps) {
    if (eps.empty() || !def.fingerprints) return false;
    for (std::uint8_t i = 0; i < def.fingerprints_count; ++i) {
        const FingerprintPair& fp = def.fingerprints[i];
        if (fp.layout && fp.layout->endpoints && row_names(fp, model, manu)) return true;
    }
    return false;
}

// A `{model, nullptr}` row: the model id with any manufacturer (z2m zigbeeModel on a gated definition).
bool has_any_manu_model(const PreparedDefinition& def, const char* model, bool ci) {
    if (!def.fingerprints) return false;
    auto lo = [](char c) { return (c >= 'A' && c <= 'Z') ? char(c + 32) : c; };
    for (std::uint8_t i = 0; i < def.fingerprints_count; ++i) {
        const FingerprintPair& fp = def.fingerprints[i];
        if (!fp.model || fp.manufacturer || fp.layout) continue;
        if (!ci) {
            if (std::strcmp(fp.model, model) == 0) return true;
            continue;
        }
        std::size_t k = 0;
        while (fp.model[k] && lo(fp.model[k]) == lo(model[k])) ++k;
        if (!fp.model[k] && !model[k]) return true;
    }
    return false;
}

bool is_tuya_styled(const PreparedDefinition& def) {
    return def.manufacturer_name_prefix ||
           (def.manufacturer_names && def.manufacturer_names_count > 0);
}

// Tuya's newer manufacturerName families. Devices now report
// `_TZE2841000000_<sfx>` or `_TZE28C1000000_<sfx>` for products that were
// registered as `_TZE284_<sfx>`, `_TZE204_<sfx>` or `_TZE200_<sfx>`; upstream
// appends the twin to each definition as it surfaces (35 of them in z2m
// v26.104.0 + v26.105.0 alone, and the mapping to a legacy prefix is not
// fixed -- `_TZE284_ncc7uahd` gained `_TZE28C1000000_`, `_TZE284_7qc2wlqr`
// gained `_TZE2841000000_`). The eight-character suffix is the product id
// and the prefix the radio/firmware family, so a name that misses under a
// new prefix is retried under the legacy ones. Only consulted when no
// definition carries the exact name, so an explicit twin still wins.
constexpr const char* kTwinPrefixes[]   = { "_TZE2841000000_", "_TZE28C1000000_" };
constexpr const char* kLegacyPrefixes[] = { "_TZE284_", "_TZE204_", "_TZE200_" };
constexpr std::size_t kLegacyPrefixCount =
    sizeof(kLegacyPrefixes) / sizeof(kLegacyPrefixes[0]);
constexpr std::size_t kManuAliasCap = 24;   // "_TZE284_" + suffix + NUL

// Fills `out` with the legacy spellings of a twin-prefixed name. Returns 0
// when `manu` is not one (or the suffix would not fit).
std::size_t manufacturer_aliases(const char* manu,
                                 char (&out)[kLegacyPrefixCount][kManuAliasCap]) {
    if (!manu) return 0;
    const char* sfx = nullptr;
    for (const char* tp : kTwinPrefixes) {
        const std::size_t tl = std::strlen(tp);
        if (std::strncmp(manu, tp, tl) == 0) { sfx = manu + tl; break; }
    }
    if (!sfx || !*sfx) return 0;
    const std::size_t sl = std::strlen(sfx);
    std::size_t n = 0;
    for (const char* lp : kLegacyPrefixes) {
        const std::size_t ll = std::strlen(lp);
        if (ll + sl + 1 > kManuAliasCap) continue;
        std::memcpy(out[n], lp, ll);
        std::memcpy(out[n] + ll, sfx, sl + 1);
        ++n;
    }
    return n;
}

}  // namespace

const PreparedDefinition* find_definition(
    const char* model_id,
    const char* manufacturer_name,
    std::span<const PreparedDefinition* const> registry) {
    return find_definition(model_id, manufacturer_name, registry, {});
}

const PreparedDefinition* find_definition(
    const char* model_id,
    const char* manufacturer_name,
    std::span<const PreparedDefinition* const> full,
    std::span<const DeviceEndpoint> eps) {
    return find_definition(model_id, manufacturer_name, full, eps, -1);
}

const PreparedDefinition* find_definition(
    const char* model_id,
    const char* manufacturer_name,
    std::span<const PreparedDefinition* const> full,
    std::span<const DeviceEndpoint> eps,
    int app_version) {
    if (!model_id || !*model_id) return nullptr;

    // Pass 0: exact (modelID, manufacturerName) pair, first def in registry
    // order. Ahead of every model pass so a plain-model sibling listed
    // earlier cannot take a device whose pair another def lists.
    for (const auto* def : full) {
        if (def && has_fingerprint_pair(*def, model_id, manufacturer_name, eps, app_version)) return def;
    }

    // Every later pass skips the defs the device's endpoints ruled out.
    auto out = [&](const PreparedDefinition* d) { return !d || vetoed(*d, model_id, manufacturer_name, eps); };
    const auto registry = full;

    // Pass 1: Tuya-style candidates (manu-discriminated). Walk first so
    // a matching TS0601 + _TZE200_xxx wins over a bare TS0601 fallback.
    for (const auto* def : registry) {
        if (out(def)) continue;
        if (!def || !is_tuya_styled(*def)) continue;
        if (!has_exact_model(*def, model_id)) continue;
        if (has_manufacturer_match(*def, manufacturer_name)) return def;
    }

    // Pass 1b: the same walk under the legacy spellings of a twin-prefixed
    // manufacturer name (see manufacturer_aliases). Runs after Pass 1 so a
    // definition that lists the exact twin is preferred.
    {
        char alias[kLegacyPrefixCount][kManuAliasCap];
        const std::size_t n = manufacturer_aliases(manufacturer_name, alias);
        for (std::size_t a = 0; a < n; ++a) {
            for (const auto* def : registry) {
                if (out(def)) continue;
                if (!def || !is_tuya_styled(*def)) continue;
                if (!has_exact_model(*def, model_id)) continue;
                if (has_manufacturer_match(*def, alias[a])) return def;
            }
        }
    }

    // Pass 2: non-Tuya candidates by exact model, and any def's any-manufacturer
    // model rows (at the def's own registry position: where an ungated sibling
    // listed right after it would match).
    for (const auto* def : registry) {
        if (out(def)) continue;
        if (!def) continue;
        if (!is_tuya_styled(*def) && has_exact_model(*def, model_id)) return def;
        if (has_any_manu_model(*def, model_id, false)) return def;
    }

    // Pass 2b: a Tuya-style def may also declare a plain zigbeeModel
    // alongside its fingerprint list (e.g. Neo NAS-AB02B0 has
    // `zigbeeModel: ["0yu2xgi"]` + `fingerprint: [TS0601 + _TZE200_…]`).
    // When the incoming model matches a non-"TS0601" zigbeeModel but
    // the manu fails Pass 1, accept the def — z2m behaves the same.
    // Manufacturer check still enforced so two defs sharing the same
    // non-TS0601 model with different mfgs don't collide.
    for (const auto* def : registry) {
        if (out(def)) continue;
        if (!def || !is_tuya_styled(*def)) continue;
        if (!has_exact_model(*def, model_id)) continue;
        if (std::strcmp(model_id, "TS0601") == 0) continue;
        if (!has_manufacturer_match(*def, manufacturer_name)) continue;
        return def;
    }

    // Pass 2c: case-insensitive exact model, after every exact-case pass
    // (z2m lowercases both sides). Non-Tuya first, then manu-gated.
    for (const auto* def : registry) {
        if (out(def)) continue;
        if (def && ((!is_tuya_styled(*def) && has_model_ci(*def, model_id)) ||
                    has_any_manu_model(*def, model_id, true))) return def;
    }
    for (const auto* def : registry) {
        if (out(def)) continue;
        if (!def || !is_tuya_styled(*def) || !has_model_ci(*def, model_id)) continue;
        if (has_manufacturer_match(*def, manufacturer_name)) return def;
    }

    // Pass 3: substring fallback (lumi-style); any-manufacturer rows count as plain models here too.
    const PreparedDefinition* best_def = nullptr;
    std::size_t best_score = 0;
    for (const auto* def : registry) {
        if (out(def)) continue;
        std::size_t score = is_tuya_styled(*def) ? 0 : longest_substr_score(*def, model_id);
        for (std::uint8_t i = 0; def->fingerprints && i < def->fingerprints_count; ++i) {
            const FingerprintPair& fp = def->fingerprints[i];
            if (fp.manufacturer || fp.layout || !fp.model) continue;
            const std::size_t len = std::strlen(fp.model);
            if (len >= kMinSubstrModelLen && len > score && !has_replacement_char(fp.model) &&
                std::strstr(model_id, fp.model))
                score = len;
        }
        if (score > best_score) {
            best_score = score;
            best_def   = def;
        }
    }
    return best_def;
}

}  // namespace zhc
