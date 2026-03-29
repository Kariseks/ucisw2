# 2026-03-29T22:35:40.472649
import vitis

client = vitis.create_client()
client.set_workspace(path="ucisw_2")

advanced_options = client.create_advanced_options_dict(dt_overlay="0")

platform = client.create_platform_component(name = "i2c_00",hw_design = "$COMPONENT_LOCATION/../czujnik_polozenia/i2c_00.xsa",os = "standalone",cpu = "ps7_cortexa9_0",domain_name = "standalone_ps7_cortexa9_0",generate_dtb = False,advanced_options = advanced_options,compiler = "gcc")

platform = client.get_component(name="i2c_00")
status = platform.build()

comp = client.create_app_component(name="i2c_app",platform = "$COMPONENT_LOCATION/../i2c_00/export/i2c_00/i2c_00.xpfm",domain = "standalone_ps7_cortexa9_0")

status = platform.build()

comp = client.get_component(name="i2c_app")
comp.build()

status = platform.build()

comp.build()

vitis.dispose()

