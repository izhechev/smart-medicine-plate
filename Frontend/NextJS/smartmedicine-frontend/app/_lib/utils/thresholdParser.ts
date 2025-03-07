export const parseThreshold = (threshold: number): string => {
    if (threshold === 0) {
        return "None";
    }
    let result = "";
    if (threshold & 1) {
        result += "Min Battery, ";
    }
    if (threshold & 2) {
        result += "Max Battery, ";
    }
    if (threshold & 4) {
        result += "Min UV, ";
    }
    if (threshold & 8) {
        result += "Max UV, ";
    }
    if (threshold & 16) {
        result += "Min Vibration, ";
    }
    if (threshold & 32) {
        result += "Max Vibration, ";
    }
    if (threshold & 64) {
        result += "Min Temperature, ";
    }
    if (threshold & 128) {
        result += "Max Temperature, ";
    }
    if (threshold & 256) {
        result += "Min Humidity, ";
    }
    if (threshold & 512) {
        result += "Max Humidity, ";
    }
    return result.slice(0, -2);
}