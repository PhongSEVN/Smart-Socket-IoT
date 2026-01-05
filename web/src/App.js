import React, { useEffect, useState } from 'react';
import './App.css';
import { BrowserRouter as Router, Routes, Route, useLocation, Navigate, useNavigate } from 'react-router-dom';
import { AnimatePresence } from 'framer-motion';
import Sidebar from './components/Sidebar';
import Header from './components/Header';
import Dashboard from './views/Dashboard';
import Devices from './views/Devices';
import Marketplace from './views/Marketplace';
import Profile from './views/Profile';
import SignIn from './views/auth/SignIn';
import SignUp from './views/auth/SignUp';
import Spaces from './views/spaces/Spaces';
import Settings from './views/Settings';

const ProtectedRoute = ({ children }) => {
    const isAuthenticated = localStorage.getItem('isAuthenticated') === 'true';
    if (!isAuthenticated) {
        return <Navigate to="/sign-in" replace />;
    }
    return children;
};

const Layout = ({ children }) => {
    const location = useLocation();
    