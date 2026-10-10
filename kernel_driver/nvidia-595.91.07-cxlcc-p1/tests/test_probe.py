import importlib.util
import pathlib
import unittest

ROOT = pathlib.Path(__file__).resolve().parents[1]


class ProbeTests(unittest.TestCase):
    @classmethod
    def setUpClass(cls):
        path = ROOT / "p1_probe.py"
        if not path.is_file():
            raise AssertionError("missing fail-closed P1 probe")
        spec = importlib.util.spec_from_file_location("p1_probe", path)
        cls.probe = importlib.util.module_from_spec(spec)
        spec.loader.exec_module(cls.probe)

    def snapshot(self):
        return dict(gpus=[dict(name="test", driver="595.91.07", uuid="GPU-test")],
                    cc_state="ON", ready="Ready", tdx_guest=True,
                    builtin_tests="Y", p1_enabled="Y", query_errors=[])

    def test_qualified_preflight_is_only_ready_to_attempt(self):
        self.assertEqual(self.probe.assess(self.snapshot()), [])

    def test_every_required_gate_fails_closed(self):
        for key, value in [("cc_state", "OFF"), ("cc_state", "DevTools"),
                           ("ready", "Not Ready"), ("tdx_guest", False),
                           ("builtin_tests", "N"), ("p1_enabled", None),
                           ("gpus", []), ("query_errors", ["NVML unavailable"])]:
            with self.subTest(key=key, value=value):
                data = self.snapshot()
                data[key] = value
                self.assertTrue(self.probe.assess(data))

    def test_driver_release_is_pinned(self):
        data = self.snapshot()
        data["gpus"][0]["driver"] = "575.57.08"
        self.assertTrue(self.probe.assess(data))

    def test_multiple_gpus_rejected(self):
        data = self.snapshot()
        data["gpus"] *= 2
        self.assertTrue(self.probe.assess(data))

    def test_parameter_abi(self):
        import ctypes
        self.assertEqual(ctypes.sizeof(self.probe.Params), 48)
        self.assertEqual(self.probe.Params.request_id.offset, 16)
        self.assertEqual(self.probe.Params.rmStatus.offset, 44)


if __name__ == "__main__":
    unittest.main()
