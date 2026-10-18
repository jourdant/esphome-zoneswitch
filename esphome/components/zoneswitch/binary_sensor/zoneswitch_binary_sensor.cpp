#include "zoneswitch_binary_sensor.h"
#include "../zoneswitch.h"
#include "esphome/core/log.h"

namespace esphome {
namespace zoneswitch {

static const char *const TAG = "zoneswitch.binary_sensor";

void ZoneSwitchBinarySensor::setup() {
  if (this->type_ == BINARY_SENSOR_METRIC_ONLINE || this->type_ == BINARY_SENSOR_METRIC_SPILL_ACTIVE) {
    this->publish_if_changed_(false);
  }
}

void ZoneSwitchBinarySensor::publish_if_changed_(bool state) {
  if (this->has_published_state_ && this->last_published_state_ == state)
    return;

  this->has_published_state_ = true;
  this->last_published_state_ = state;
  this->publish_state(state);
}

void ZoneSwitchBinarySensor::dump_config() {
  LOG_BINARY_SENSOR("", "ZoneSwitch Binary Sensor", this);
  if (this->type_ == BINARY_SENSOR_METRIC_ZONE) {
    ESP_LOGCONFIG(TAG, "  Type: zone");
    ESP_LOGCONFIG(TAG, "  Zone: %u", this->zone_);
  } else if (this->type_ == BINARY_SENSOR_METRIC_SPILL_ACTIVE) {
    ESP_LOGCONFIG(TAG, "  Type: spill_active");
  } else {
    ESP_LOGCONFIG(TAG, "  Type: online");
  }
}

void ZoneSwitchBinarySensor::on_mask_update(uint8_t mask) {
  if (this->type_ == BINARY_SENSOR_METRIC_SPILL_ACTIVE) {
    this->publish_if_changed_((mask & ZoneSwitch::STATUS_SPILL_ACTIVE) != 0);
    return;
  }
  if (this->type_ != BINARY_SENSOR_METRIC_ZONE)
    return;

  if (this->zone_ < 1 || this->zone_ > 6)
    return;

  const uint8_t bit = (uint8_t) (1 << (this->zone_ - 1));
  this->publish_if_changed_((mask & bit) != 0);
}

void ZoneSwitchBinarySensor::on_diagnostics_update(uint8_t node_addr, bool online, uint32_t rx_ok_count,
                                                   uint32_t rx_bad_count) {
  (void) node_addr;
  (void) rx_ok_count;
  (void) rx_bad_count;
  if (this->type_ != BINARY_SENSOR_METRIC_ONLINE)
    return;

  this->publish_if_changed_(online);
}

}  // namespace zoneswitch
}  // namespace esphome
