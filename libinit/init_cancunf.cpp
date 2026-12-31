/*
 * SPDX-License-Identifier: Apache-2.0
 */

#include <string>
#include <vector>

#include <android-base/properties.h>
#define _REALLY_INCLUDE_SYS__SYSTEM_PROPERTIES_H_
#include <sys/_system_properties.h>

#include "vendor_init.h"

using android::base::GetProperty;

namespace {

const std::vector<std::string> kRoPropsSourceOrder = {
    "",
    "bootimage.",
    "odm.",
    "product.",
    "system.",
    "system_ext.",
    "vendor.",
    "vendor_dlkm.",
};

void property_override(const std::string& prop, const std::string& value, bool add = true) {
    prop_info* pi = const_cast<prop_info*>(__system_property_find(prop.c_str()));
    if (pi != nullptr) {
        __system_property_update(pi, value.c_str(), value.size());
    } else if (add) {
        __system_property_add(prop.c_str(), prop.size(), value.c_str(), value.size());
    }
}

void set_ro_product_prop(const std::string& prop, const std::string& value) {
    for (const auto& source : kRoPropsSourceOrder) {
        property_override("ro.product." + source + prop, value);
    }
}

void load_variant_props() {
    const std::string sku = GetProperty("ro.boot.hardware.sku", "");
    const std::string first_api_level = GetProperty("ro.product.first_api_level", "");

    std::string marketname = "moto g54 5G";
    std::string model = sku.empty() ? "moto g54 5G" : sku;
    std::string name = "cancunf_g_sysq";

    if (sku == "XT2343-3") {
        name = "cancunf_cn_sys";
    } else if (sku == "XT2431-1" || sku == "XT2431-3") {
        marketname = "moto g64 5G";
    } else if (sku == "XT2431-2") {
        marketname = "moto g64y 5G";
    }

    set_ro_product_prop("brand", "motorola");
    set_ro_product_prop("device", "cancunf");
    set_ro_product_prop("manufacturer", "motorola");
    set_ro_product_prop("model", model);
    set_ro_product_prop("name", name);
    property_override("ro.product.marketname", marketname);

    if (first_api_level == "34") {
        property_override("ro.product.vendor.name", "cancunf_g_vext");
    }
}

}  // namespace

namespace android {
namespace init {

void vendor_load_properties() {
    load_variant_props();
}

}  // namespace init
}  // namespace android
