"""Win32 mapped vehicle methods shared by the RTM-full variant."""
import hashlib


OWNER = 'src/havok/physics/vehicle/hkpvehicleinstance.cpp'
VARIANT = OWNER[:-4] + '_rtmfull_variant.cpp'

# 2539 owns these entry points. 2544 owns E387E0 and retains its
# WheelInfo initializer and local UpdateVehicleComponents implementation.
SHARED = (
    '6f50', '6f60', '6fa0', '7020', '7080', '7160', '71a0', '7820',
    '7880', '78e0', '7910', '8080', '8140', '85e0', '8a30', '8b20',
    '8bf0', '9030', '9190', '9210', '92f0', '9400', '9480',
)
PINS = {
    OWNER: 'bd59373f1b5c96fffdce195842270e3be75668e9f35fd42a165140f198f4ef6b',
    VARIANT: '6ab846a3544e7a111450097b9a8f21905f3b0be6a8aa3f5a42dd4a7cd0c74604',
}


def vehicle_body(text, suffix):
    marker = '// @fnv 0x00e3' + suffix
    if text.count(marker) != 1:
        raise ValueError(f'Expected one vehicle definition: {marker}')
    start = text.index(marker)
    return text[start:text.index('\n}', start) + 2]


def vehicle_owners(text, path):
    if path not in PINS:
        return text
    bodies = [vehicle_body(text, suffix) for suffix in SHARED]
    if hashlib.sha256('\n'.join(bodies).encode()).hexdigest() != PINS[path]:
        raise ValueError(f'Recheck Win32 vehicle ownership in {path}')
    if path == VARIANT:
        for body in bodies:
            text = text.replace(body, '\n' * body.count('\n'), 1)
    return text
