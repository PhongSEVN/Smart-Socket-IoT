import React, { useState, useEffect } from 'react';
import { motion } from 'framer-motion';
import { useSearchParams } from 'react-router-dom';
import { MdArrowBack, MdKeyboardArrowDown, MdSkipPrevious, MdSkipNext, MdPlayArrow, MdPause, MdAcUnit, MdAir, MdNightsStay, MdLoop, MdSpeaker, MdLightbulb, MdTv, MdTimer, MdBolt, MdWbSunny, MdCloud, MdOpacity, MdThermostat, MdWaterDrop, MdAdd } from 'react-icons/md';
import { BsToggle2Off, BsToggle2On, BsBatteryFull, BsSpotify, BsThermometerHalf, BsDropletFill, BsLightningFill } from 'react-icons/bs';
import { apiService } from '../services/api';

import { API_BASE_URL } from '../constants/api';

const Devices = () => {
    const [searchParams] = useSearchParams();
    const [activeTab, setActiveTab] = useState('All scenes');

    