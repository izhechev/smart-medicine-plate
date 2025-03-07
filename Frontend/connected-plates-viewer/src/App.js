import React from 'react';
import { BrowserRouter, Routes, Route } from "react-router-dom";
import './index.css';
import Home from './pages/Home';
import Plates from "./pages/Plates";
import Plate from "./pages/Plate";
import Register from './pages/Register';
import Login from './pages/Login';
import Unauthorized from './pages/Unauthorized';
import NoPage from "./pages/NoPage";
import RequireAuth from './components/RequireAuth';
import { MantineProvider, ColorSchemeProvider } from '@mantine/core';
import Layout from './components/Layout';
import { useState, useEffect } from 'react';
import { NotificationsProvider } from '@mantine/notifications';
import { Settings } from './pages/Settings';
import { AuthProvider } from './context/AuthProvider';
import Logout from './pages/Logout';

const ROLES = {
  'User': 1012,
  'Admin': 3621
}

const App = () => {
  const [colorScheme, setColorScheme] = useState({ colorScheme: 'light' });

  const toggleColorScheme = (value) => {
    const nextColorScheme = value || (colorScheme === 'dark' ? 'light' : 'dark');
    setColorScheme(nextColorScheme);
    localStorage.setItem('colorScheme', nextColorScheme);
  };

  useEffect(() => {
    document.title = 'Connected plates viewer'
    let savedScheme = localStorage.getItem('colorScheme');
    setColorScheme(savedScheme);
  }, []);

  return (
    <ColorSchemeProvider colorScheme={colorScheme} toggleColorScheme={toggleColorScheme}>
      <MantineProvider theme={{ colorScheme }} withGlobalStyles withNormalizeCSS>
        <NotificationsProvider>
          <BrowserRouter>
            <AuthProvider>
              <Layout>
                <Routes>
                  <Route index element={<Home />} />
                  <Route path="login" element={<Login />} />
                  <Route path="logout" element={<Logout/> } />
                  <Route path="unauthorized" element={<Unauthorized />} />
                  <Route element={<RequireAuth allowedRoles={[ROLES.User, ROLES.Admin]} />}>
                    <Route path='plates' element={<Plates />} />
                    <Route path='plates/:id' element={<Plate />} />
                    <Route path='settings' element={<Settings />} />
                  </Route>
                  <Route element={<RequireAuth allowedRoles={[ROLES.Admin]} />}>
                    <Route path="register" element={<Register />} />
                  </Route>
                  <Route path="*" element={<NoPage />} />
                </Routes>
              </Layout>
            </AuthProvider>
          </BrowserRouter>
        </NotificationsProvider>
      </MantineProvider>
    </ColorSchemeProvider>
  );
};

export default App;