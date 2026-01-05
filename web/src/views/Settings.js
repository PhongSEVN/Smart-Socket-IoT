import React, { useState, useEffect } from 'react';
import { motion } from 'framer-motion';
import { MdEdit, MdArrowDropDown, MdCheck, MdImage } from 'react-icons/md';

const Settings = () => {
    const [activeTab, setActiveTab] = useState('Account information');
    const [showCountryMenu, setShowCountryMenu] = useState(false);
    const [selectedCountry, setSelectedCountry] = useState({ code: '+49', flag: 'https://flagcdn.com/w40/de.png', name: 'Germany' });
    const [userAvatar, setUserAvatar] = useState('https://i.pravatar.cc/150?img=35');

    const [formData, setFormData] = useState({
        fullName: '',
        phone: '',
        email: ''
    });

    useEffect(() => {
        