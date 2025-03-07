import { Modal } from "@mantine/core";
import { useEffect, useState } from "react";
import ModalConnectPage from "./ModalConnectPage";
import ModalNamePage from "./ModalNamePage";
import ModalScanPage from "./ModalScanPage";
import { showNotification } from '@mantine/notifications';
import { IconCheck, IconAlertTriangle } from "@tabler/icons";
import useAxiosPrivate from "../../hooks/useAxiosPrivate";

const baseURL = process.env.REACT_APP_BACKENDAPIBASEURL + "plates/";

const NewPlateModal = (props) => {
    const [page, setPage] = useState(0);
    const [plateData, setPlateData] = useState({});
    const axiosPrivate = useAxiosPrivate();

    function setPlateName(name) {
        let newPlateData = plateData;
        newPlateData.name = name;
        setPlateData(newPlateData);
    }

    function setPlateType(plateType) {
        let newPlateData = plateData;
        newPlateData.plateType = plateType;
        setPlateData(newPlateData);
    }

    function submitPlate() {
        console.log('Adding this plate: ',  plateData);

        axiosPrivate.post(baseURL, {
            IMEI: plateData.IMEI,
            name: plateData.name,
            plateType: plateData.plateType
          })
          .then(function (response) {
            console.log(response);
            props.refresh();
            props.setOpened(false);
            showNotification({
                title: 'New plate has been added ('+plateData.name+')',
                message: 'A new plate with IMEI: ' + plateData.IMEI +' has been added.',
                color: 'teal',
                icon: <IconCheck />,
                autoClose: 5000,
            });
          })
          .catch(function (error) {
            console.log(error);
            props.setOpened(false);
            
            showNotification({
                title: 'Something went wrong when adding the plate',
                message: 'Error details: ' + error,
                color: 'red',
                icon: <IconAlertTriangle />,
                autoClose: false,
            });
          });
    }

    useEffect(() => {
        if(!props.opened) {
            setPage(0);
            setPlateData({});
        }
    }, [props.opened]);

    return (
        <Modal
            opened={props.opened}
            onClose={() => {
                props.setOpened(false);

                }}
            title="Add a new plate"
        >
            {(page === 0) ? <ModalScanPage setPlateIMEI={(imei) => setPlateData({IMEI:imei})} nextPage={() => setPage(1)} /> : null}
            {(page === 1) ? <ModalConnectPage imei={plateData.IMEI} nextPage={() => setPage(2)} /> : null}
            {(page === 2) ? <ModalNamePage imei={plateData.IMEI} setPlateName={(name) => setPlateName(name)} setPlateType={(plateType) => setPlateType(plateType)} nextPage={submitPlate} /> : null}
        </Modal>
    );
  };
  
  export default NewPlateModal;