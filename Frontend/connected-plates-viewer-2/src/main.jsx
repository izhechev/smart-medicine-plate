import React from 'react'
import ReactDOM from 'react-dom/client'
import Login from "./pages/login/Login.jsx";
import Home from "./pages/Home.jsx";
import Layout from "./Layout.jsx";
import {BrowserRouter, Navigate, Route, Routes} from "react-router-dom";
import { MantineProvider } from "@mantine/core";

import "@mantine/core/styles.css";
import {CookiesProvider} from "react-cookie";

export default function App() {
    return (
        <React.StrictMode>
            <CookiesProvider defaultSetOptions={{path: "/"}}>
                <MantineProvider>
                    <BrowserRouter>
                        <Routes>
                            <Route path="/" element={<Layout />}>
                                <Route index element={<Home />} />
                            </Route>
                            <Route path="login" element={<Login />} />
                            <Route path="*" element={<Navigate to="." />}/>
                        </Routes>
                    </BrowserRouter>
                </MantineProvider>
            </CookiesProvider>
        </React.StrictMode>
    );
}

const root = ReactDOM.createRoot(document.getElementById('root'));
root.render(<App />);