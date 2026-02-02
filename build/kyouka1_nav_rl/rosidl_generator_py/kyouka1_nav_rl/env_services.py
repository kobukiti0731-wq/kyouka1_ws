import time
from typing import Optional


def wait_for_data(getter, timeout_sec: float = 2.0, poll_dt: float = 0.02) -> Optional[object]:
    start = time.time()
    while time.time() - start < timeout_sec:
        data = getter()
        if data is not None:
            return data
        time.sleep(poll_dt)
    return None
