import axios from "axios";

// const BASE_URL = "http://localhost:8080";

const BASE_URL = process.env.REACT_APP_BACKENDAPIBASEURL;

// const BASE_URL = 'https://144.178.123.231/api';

const options = {};

export const getFromAPI = async (url) => {
    console.log("getFromApi USED");
    const {data} = await axios.get(`${BASE_URL}${url}`, options);
    return data;
}