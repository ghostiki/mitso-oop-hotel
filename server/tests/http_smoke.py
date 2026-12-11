import json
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
        payload = json.load(response)
        assert response.code == status, (method, path, status, response.code, payload)
        print(method, path, response.code)
        return payload, response.headers

with subprocess.Popen([str(Path("server/build-ninja/hotel.exe").resolve())],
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
    finally:
        server.terminate()
