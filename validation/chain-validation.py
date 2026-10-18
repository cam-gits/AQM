import hashlib
import json

errors = []
firstRecord = True
lineNumber = 0
prevSeq = 0
reboots = []

with open("aqm.jsonl", "r") as file:                                                                                        
    for line in file:
        lineNumber += 1
        record = json.loads(line)
        seq = record["seq"]
        prevRecord = record["prev"]
        stored_hash = record.pop("hash")
        pre_hash = json.dumps(record, separators=(',', ':')).encode('utf-8')
        string_hash = hashlib.sha256(pre_hash).hexdigest()

        if firstRecord == True:
            prevHash = record["prev"]
            firstRecord = False

        if stored_hash != string_hash:
            errors.append(f"Hash mismatch at line {lineNumber}, timestamp {record['time']}")
        if seq == 1 and prevSeq > 0:
            reboots.append(f"Device reboot at line {lineNumber}, timestamp {record['time']}")
            prevSeq = 0
        if prevHash != prevRecord:
            errors.append(f"Chain link broken at line {lineNumber}, timestamp {record['time']}")
        if seq != prevSeq + 1:
            gap = seq - (prevSeq + 1)
            errors.append(f"{gap} records missing at line {lineNumber}, timestamp {record['time']}")

        prevSeq = seq
        prevHash = stored_hash

if reboots:
    print(f"{len(reboots)} reboots detected:")
    for reboot in reboots:
        print(f"{reboot}")
if errors:
    print(f"{len(errors)} issues detected:")
    for error in errors:
        print(f"{error}")
else:
    print(f"{lineNumber} line chain validated. No tamper detected")

