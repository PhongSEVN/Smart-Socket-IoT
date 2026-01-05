import React, { useState } from 'react';
import { MdArrowBack } from 'react-icons/md';
import { BsToggle2Off, BsToggle2On } from 'react-icons/bs';
import ScenesList from './ScenesList';

const RouterView = ({ deviceId, onBack }) => {
    const [isOn, setIsOn] = useState(true);
    const [guestNetwork, setGuestNetwork] = useState(false);
    const [connectedDevices] = useState(12);

    const routerImg = require('../../assets/img/devices/router.png');

    return (
        <div style={styles.detailContainer}>
            <div style={styles.leftCol}>
                <div style={styles.breadCrumb}>
                    <div style={styles.backButton} onClick={onBack}> <MdArrowBack /> </div>
                    <div style={{ marginLeft: '15px' }}>
                        <div style={styles.crumbLabel}>Living room</div>
                        <div style={styles.crumbTitle}>WiFi Router</div>
                    </div>
                </div>

                <div style={styles.productDisplay}>
                    <div style={styles.circleBg}></div>
                    <img src={routerImg} alt="Router" style={styles.productImage} />
                </div>

                <div style={styles.controlsSection}>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Power</span>
                        <div onClick={() => setIsOn(!isOn)} style={{ cursor: 'pointer' }}>
                            {isOn ? <BsToggle2On size={30} color="#2B6FF4" /> : <BsToggle2Off size={30} color="#E0E5F2" />}
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Guest Network</span>
                        <div onClick={() => setGuestNetwork(!guestNetwork)} style={{ cursor: 'pointer' }}>
                            {guestNetwork ? <BsToggle2On size={30} color="#2B6FF4" /> : <BsToggle2Off size={30} color="#E0E5F2" />}
                        </div>
                    </div>
                    <div style={styles.controlRow}>
                        <span style={styles.controlLabel}>Connected Devices</span>
                        <span style={{ fontWeight: '700', color: '#2B3674', fontSize: '18px' }}>{connectedDevices}</span>
                    </div>
                </div>
            </div>
            <div style={styles.rightCol}>
                <div style={{
                    padding: 20, borderRadius: 20, backgroundColor: '#fff',
                    boxShadow: '0 5px 20px rgba(0,0,0,0.02)', border: '1px solid #F4F7FE',
                    marginBottom: 20
                }}>
                    <div style={{ fontSize: 14, color: '#A3AED0', marginBottom: 5 }}>Download Speed</div>
                    <div style={{ fontSize: 32, fontWeight: '700', color: '#2B6FF4' }}>245.5 <span style={{ fontSize: 16, color: '#A3AED0' }}>Mbps</span></div>
                </div>
                <div style={{
                    padding: 20, borderRadius: 20, backgroundColor: '#fff',
                    boxShadow: '0 5px 20px rgba(0,0,0,0.02)', border: '1px solid #F4F7FE',
                }}>
                    <div style={{ fontSize: 14, color: '#A3AED0', marginBottom: 5 }}>Upload Speed</div>
                    <div style={{ fontSize: 32, fontWeight: '700', color: '#01B574' }}>120.2 <span style={{ fontSize: 16, color: '#A3AED0' }}>Mbps</span></div>
                </div>
                <ScenesList limit={2} />
            </div>
        </div>
    );
};

const styles = {
    detailContainer: {
        display: 'flex',
        gap: '40px',
        height: '100%'
    },
    leftCol: {
        flex: 1,
        borderRight: '1px solid #F4F7FE',
        paddingRight: '40px',
        display: 'flex',
        flexDirection: 'column'
    },
    rightCol: {
        flex: 1,
        display: 'flex',
        flexDirection: 'column',
        gap: '30px'
    },
    breadCrumb: {
        display: 'flex',
        alignItems: 'center',
        marginBottom: '40px'
    },
    backButton: {
        width: '40px',
        height: '40px',
        borderRadius: '12px',
        backgroundColor: '#F4F7FE',
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        cursor: 'pointer',
        color: '#2B3674'
    },
    crumbLabel: {
        fontSize: '12px',
        color: '#A3AED0'
    },
    crumbTitle: {
        fontSize: '20px',
        fontWeight: '700',
        color: '#2B3674'
    },
    productDisplay: {
        position: 'relative',
        flex: 1,
        display: 'flex',
        alignItems: 'center',
        justifyContent: 'center',
        minHeight: '300px'
    },
    circleBg: {
        position: 'absolute',
        width: '300px',
        height: '300px',
        borderRadius: '50%',
        border: '1px solid #F4F7FE',
        zIndex: 1
    },
    productImage: {
        position: 'relative',
        zIndex: 2,
        width: '200px',
        height: '250px',
        objectFit: 'contain'
    },
    controlsSection: {
        display: 'flex',
        flexDirection: 'column',
        gap: '25px',
        paddingBottom: '20px'
    },
    controlRow: {
        display: 'flex',
        justifyContent: 'space-between',
        alignItems: 'center'
    },
    controlLabel: {
        fontSize: '16px',
        fontWeight: '500',
        color: '#2B3674'
    }
};

export default RouterView;
