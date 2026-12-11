import subprocess
from pathlib import Path

def mutation(path, before, after, prepare, test):
    file = Path(path)
    original = file.read_bytes()
    signature = before.encode()
    if original.count(signature) < 1:
        raise ValueError(f"Missing mutation target in {file}")
    try:
        file.write_bytes(original.replace(signature, after.encode(), 1))
        if prepare:
            subprocess.run(prepare, check=True)
        result = subprocess.run(test, check=False)
        if result.returncode != 1:
            raise RuntimeError(f"Expected a failed test, got code {result.returncode}: {file}")
        print(f"Mutation detected in {file}", flush=True)
    finally:
        file.write_bytes(original)
        if prepare:
            subprocess.run(prepare, check=True)

mutation("server/include/hotel/booking.hpp", "from_ < other.to_ && other.from_ < to_",
         "from_ < other.to_ || other.from_ < to_",
         ["cmake", "--build", "server/build-ninja", "--target", "hotel_tests"],
         [str(Path("server/build-ninja/hotel_tests.exe").resolve()),
          "--gtest_filter=BookingServiceTest.AcceptsAdjacentAndDifferentRoom"])

mutation("client/src/store/HotelStore.ts", "if (this.#state.pending) return;",
         "if (false) return;", [],
         ["node", "client/node_modules/vitest/vitest.mjs", "run", "--root", "client", "src/store/HotelStore.test.ts"])
