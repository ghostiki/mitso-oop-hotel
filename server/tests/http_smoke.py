import json
from concurrent.futures import ThreadPoolExecutor
import subprocess
import time
from pathlib import Path
from urllib.request import Request, urlopen
from urllib.error import HTTPError, URLError

def check(method, path, status, body=None):
    data = None if body is None else json.dumps(body).encode()
    request = Request("http://127.0.0.1:8080" + path, data=data, method=method,
                      headers={"Content-Type": "application/json"})
    try:
        response = urlopen(request, timeout=2)
    except HTTPError as error:
        response = error
    with response:
        payload = None if response.code == 204 else json.load(response)
        assert response.code in (status if isinstance(status, tuple) else (status,)), (method, path, status, response.code, payload)
        print(method, path, response.code)
        return payload, response.headers

with subprocess.Popen([str(Path("server/build-ninja/hotel.exe").resolve()), "--demo"],
                      creationflags=subprocess.CREATE_NO_WINDOW) as server:
    try:
        for attempt in range(30):
            if server.poll() is not None:
                raise RuntimeError("Server exited")
            try:
                check("GET", "/api/rooms", 200)
                break
            except URLError:
                time.sleep(0.15)
        else:
            raise RuntimeError("Server did not start")
        check("GET", "/api/rooms/101", 200)
        check("GET", "/api/rooms/missing", 404)
        new_room = {"id": "305", "name": "Проверка", "kind": "comfort", "capacity": 4, "price": 170}
        _, headers = check("POST", "/api/rooms", 201, new_room)
        assert headers["Location"] == "/api/rooms/305"
        check("GET", headers["Location"], 200)
        check("POST", "/api/rooms", 409, new_room)
        error, _ = check("POST", "/api/rooms", 400, {**new_room, "name": ""})
        assert "name" in error["fields"]
        updated, _ = check("PATCH", "/api/rooms/305", 200, {"price": 180})
        assert updated["price"] == 180 and updated["capacity"] == 4
        _, headers = check("POST", "/api/guests", 201, {"id": "G9", "name": "Тест"})
        assert headers["Location"] == "/api/guests/G9"
        check("PATCH", headers["Location"], 200, {"name": "Анна"})
        booking = {"roomId": "101", "guestId": "G9", "arrival": "2027-01-10", "departure": "2027-01-12"}
        def reserve_once(_):
            payload, _ = check("POST", "/api/bookings", (201, 409), booking)
            return payload
        with ThreadPoolExecutor(2) as pool:
            outcomes = list(pool.map(reserve_once, range(2)))
        assert sum("id" in outcome for outcome in outcomes) == 1
        check("POST", "/api/bookings", 400, {**booking, "departure": "2027-01-10"})
        check("POST", "/api/bookings", 201, {**booking, "arrival": "2027-01-12", "departure": "2027-01-14"})
        check("POST", "/api/bookings/B1/cancel", 200)
        check("POST", "/api/bookings/B1/cancel", 409)
        check("POST", "/api/bookings", 201, booking)
        check("DELETE", "/api/rooms/101", 409)
        check("DELETE", "/api/rooms/305", 204)
        check("DELETE", "/api/rooms/305", 404)
    finally:
        server.terminate()
