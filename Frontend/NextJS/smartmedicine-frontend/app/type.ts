type ApiResponse<T> = {
    success: boolean;
    statusCode: number;
    data?: T;
    errors?: Errors;
};

type CurrentUser = {
    id: number;
    userName: string;
    fullName: string;
    profileImage: string;
    email: string;
    roles: string[];
    alarmCount: number;
};

type User = {
    id: number;
    userName: string;
    fullName: string;
    profileImage: string;
    email: string;
    roles: string[];
};

type Plate = {
    id: number;
    imei: string;
    name: string;
    description: string;
    identify: boolean;
    group?: PlateGroup;
    data?: PlateData[];
    alarms?: Alarm[];
};

type PlateGroup = {
    id: number;
    name: string;
    description: string;
    threshold?: PlateGroupThreshold;
    plates?: Plate[];
};

type PlateData = {
    time: number;
    batteryPercentage: number;
    light: number;
    gForce: number;
    temperature: number;
    humidity: number;
    breachedThresholds: string[];
};

type PlateGroupThreshold = {
    batteryPercentageMin: number;
    batteryPercentageMax: number;
    lightMin: number;
    lightMax: number;
    gForceMin: number;
    gForceMax: number;
    temperatureMin: number;
    temperatureMax: number;
    humidityMin: number;
    humidityMax: number;
};

type Alarm = {
    id: number;
    time: number;
    value: number;
    threshold: number;
    breachedThreshold: number;
    acknowledged: boolean;
};

type FormProps = {
    children: any;
    action: (currentState: FormState, formData: FormData) => Promise<any>;
    className?: string;
    submitText?: string;
    submitButton: boolean;
};

type Errors = {
    [key: string]: string[];
};

type FormState = {
    errors?: Errors;
    message?: string;
};
