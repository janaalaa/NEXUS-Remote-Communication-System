import json

PREFIX = "NEXUS_EVENT:"


def parse_nexus_event(serial_line):

    serial_line = serial_line.strip()

    # Check if this is a NEXUS event
    if not serial_line.startswith(PREFIX):
        return None

    # Extract JSON part
    json_data = serial_line[len(PREFIX):]

    try:
        event = json.loads(json_data)

        # Validate required fields
        required_fields = ["type", "id", "data"]

        for field in required_fields:
            if field not in event:
                raise ValueError(f"Missing field: {field}")

        return event

    except (json.JSONDecodeError, ValueError) as error:
        print(f"[PARSER] Invalid Event: {error}")
        return None


if __name__ == "__main__":

    test_events = [
        'NEXUS_EVENT:{"type":"HELP","id":"0001","data":"NO_GPS"}',

        'NEXUS_EVENT:{"type":"NORMAL","id":"0002","data":"LAT:38.889470,LON:-77.035230"}',

        'NEXUS_EVENT:{"type":"EMERGENCY","id":"0003","data":"LAT:38.889470,LON:-77.035230"}'
    ]

    print("NEXUS EVENT PARSER TEST")
    print("=======================")

    for line in test_events:

        event = parse_nexus_event(line)

        if event:
            print(f"Type: {event['type']}")
            print(f"ID: {event['id']}")
            print(f"Data: {event['data']}")
            print("Status: Successfully Parsed")
            print("-----------------------")