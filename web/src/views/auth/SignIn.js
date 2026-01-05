import React, { useState, useEffect } from 'react';
import { useNavigate } from 'react-router-dom';
import { motion, AnimatePresence } from 'framer-motion';
import { FcGoogle } from 'react-icons/fc';
import { FaFacebook, FaApple } from 'react-icons/fa';
import { MdOutlineRemoveRedEye, MdVisibilityOff, MdLightbulb } from 'react-icons/md';
import splashImg from '../../assets/img/splash.png';
import backLoginImg from '../../assets/img/backlogin.png';
import { apiService } from '../../services/api';

const SignIn = () => {
    const navigate = useNavigate();
    const [showSplash, setShowSplash] = useState(true);
    const [email, setEmail] = useState('');
    const [password, setPassword] = useState('');
    const [showPassword, setShowPassword] = useState(false);
    const [currentSlide, setCurrentSlide] = useState(0);
    const [showWelcome, setShowWelcome] = useState(false);
    const [userInfo, setUserInfo] = useState(null);

    