# HID support component for devices using badge-bsp

Adds HID support to badge devices having a USB host connector, like Tanmatsu

Vendored copy of <https://github.com/hfmanson/esp32-components-hidhost>
(tag `v1.0.0`, commit `ea94927`), kept in this repo instead of
`managed_components/` so we can patch it locally. Only change versus upstream:
`idf_component.yml` asks for `badge-bsp ^2.0.0` instead of `^0.9.2`, which the
published 1.0.0 release would otherwise pin and block BSP 2.

## License

The contents of this repository are made available under the terms of the MIT license, see [LICENSE](LICENSE) for the full license text.

## Usage
- call `hid_init()` on startup
- call `handle_hid_events()` periodically to handle connect/disconnect events
