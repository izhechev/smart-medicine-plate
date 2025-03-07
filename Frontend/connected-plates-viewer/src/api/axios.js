import axios from 'axios';
const BASE_URL = process.env.REACT_APP_BACKENDAPIBASEURL;
// const BASE_URL = 'https://144.178.123.231/api/';

export default axios.create({
    baseURL: BASE_URL
});

export const axiosPrivate = axios.create({
    baseURL: BASE_URL,
    headers: { 'Content-Type': 'application/json' },
    withCredentials: true
});