import argparse
import requests

COMMANDS = {"forward", "backward", "left", "right", "stop"}

def main():
    parser = argparse.ArgumentParser(description="Control the ESP32 rover")
    parser.add_argument("--host", required=True, help="ESP32 controller IP")
    parser.add_argument("command", choices=sorted(COMMANDS))
    args = parser.parse_args()
    url = f"http://{args.host}/move"
    try:
        response = requests.get(url, params={"cmd": args.command}, timeout=3)
        response.raise_for_status()
        print(response.text)
    except requests.RequestException as exc:
        raise SystemExit(f"Could not reach rover: {exc}")

if __name__ == "__main__":
    main()
